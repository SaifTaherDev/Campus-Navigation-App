//  Config
const MOCK_MODE = true; // flip to false when connecting server
const API_BASE = 'http://localhost:8080/api';
const SHOW_COMPLEXITY_REPORT = false; // flip to false for user
const SHOW_REACHABLE_FROM = false; // unneeded since every room is reachable if in building

//  Floor Images
const FLOORS = {
  plaza:  { name: 'Plaza',  image: 'plaza.png',  width: 10235, height: 9274 },
  first:  { name: 'First',  image: 'first.png',  width: 10158, height: 8899 },
  second: { name: 'Second', image: 'second.png', width: 10283, height: 9298 },
  campus: { name: 'Campus Map', image: '2scale.png', width: 899, height: 554 }
};

const FLOOR_PREFIX = {
  campus: 'cmp_',
  plaza: 'plz_',
  first: 'fst_',
  second: 'sec_'
};

const TYPE_COLOR = {
  internal: '#607D8B',
  room: '#3B6FE0',
  campus: '#187B63',
  stairs: '#7C3AED',
  elevator: '#009688',
  wc_m: '#1565C0',
  wc_f: '#AD1457',
  path: '#FFD600'
};

// Global State
let cy;
let graphData = { nodes: [], edges: [] };
let sseGraphData = { nodes: [], edges: [] };
let campusGraphData = { nodes: [], edges: [] };
let currentView = 'sse';
let currentFloor = 'second';
const PATHFINDING_MODE = 'dijkstra';
let liveLocationId = null;
let activePathIds = [];
// Each entry: { floor, pathIds } — one per floor segment in a cross-floor route.
let activePathSegments = [];

//  Loading from the text files
async function loadTextFile(path) {
  const response = await fetch(path);
  if (!response.ok) throw new Error(`Could not load ${path}`);
  return response.text();
}

// Finding which floor a node id belongs to from its prefix.
function floorFromId(id) {
  if (id.startsWith('cmp_')) return 'campus';
  if (id.startsWith('sec_')) return 'second';
  if (id.startsWith('fst_')) return 'first';
  if (id.startsWith('plz_')) return 'plaza';
  return 'second';
}

// Internal x nodes stay small while stairs and elevators get special shapes.
function nodeType(label, id) {
  if (label === 'x') return 'internal';
  if (id.startsWith('cmp_')) return 'campus';
  if (label.startsWith('ST')) return 'stairs';
  if (label.startsWith('ET')) return 'elevator';
  if (label.endsWith('_wc_m')) return 'wc_m';
  if (label.endsWith('_wc_f')) return 'wc_f';
  return 'room';
}

// Reading one floor vertices file into node objects.
function parseVertices(text, floor) {
  const nodes = [];
  const lines = text.split(/\r?\n/);

  // Each line is: id x y label. The coordinates start at the image top-left.
  lines.forEach(line => {
    const parts = line.trim().split(/\s+/);
    if (parts.length < 4) return;

    const id = parts[0];
    const label = parts.slice(3).join(' ');
    const type = nodeType(label, id);

    nodes.push({
      id,
      x: Number(parts[1]),
      y: Number(parts[2]),
      label,
      name: label === 'x' ? id : label,
      floor,
      type
    });
  });

  return nodes;
}

// Reading one floor edges file into undirected edges.
function parseEdges(text) {
  const edges = [];
  const seen = new Set();
  const lines = text.split(/\r?\n/);

  // The file stores both directions. We draw one line and keep the weight.
  lines.forEach(line => {
    const parts = line.trim().split(/\s+/);
    if (parts.length < 3) return;

    const from = parts[0];
    const to = parts[1];
    const weight = Number(parts[2]);
    const key = [from, to].sort().join('|');

    if (seen.has(key)) return;
    seen.add(key);
    edges.push({ from, to, weight, floor: floorFromId(from) });
  });

  return edges;
}

// Loading all SSE floor graph files and combining them into one graph.
async function loadSseGraph() {
  const floorFiles = [
    { floor: 'plaza', vertices: 'plz_vertices.txt', edges: 'plz_edges.txt' },
    { floor: 'first', vertices: 'fst_vertices.txt', edges: 'fst_edges.txt' },
    { floor: 'second', vertices: 'sec_vertices.txt', edges: 'sec_edges.txt' }
  ];

  const graphParts = await Promise.all(floorFiles.map(async file => {
    const vertexText = await loadTextFile(file.vertices);
    const edgeText = await loadTextFile(file.edges);

    return {
      nodes: parseVertices(vertexText, file.floor),
      edges: parseEdges(edgeText)
    };
  }));

  return {
    nodes: graphParts.flatMap(part => part.nodes),
    edges: graphParts.flatMap(part => part.edges)
  };
}

// Loading the campus graph files into their own graph.
async function loadCampusGraph() {
  const vertexText = await loadTextFile('cmp_vertices.txt');
  const edgeText = await loadTextFile('cmp_edges.txt');

  return {
    nodes: parseVertices(vertexText, 'campus'),
    edges: parseEdges(edgeText)
  };
}

// Returns the graph for the current map mode.
function activeGraphData() {
  return currentView === 'campus' ? campusGraphData : sseGraphData;
}

//  MOCK API
const MockAPI = {
  async getGraph() {
    if (graphData.nodes.length === 0) {
      sseGraphData = await loadSseGraph();
      campusGraphData = await loadCampusGraph();
      graphData = {
        nodes: [...sseGraphData.nodes, ...campusGraphData.nodes],
        edges: [...sseGraphData.edges, ...campusGraphData.edges]
      };
    }
    return structuredClone(graphData);
  },

  async shortest(fromId, toId, mode) {
    const activeGraph = activeGraphData();
    const nodes = activeGraph.nodes;
    const edges = activeGraph.edges;

    const adj = {};
    nodes.forEach(n => { adj[n.id] = []; });
    edges.forEach(e => {
      adj[e.from].push({ to: e.to, w: e.weight });
      adj[e.to].push({ to: e.from, w: e.weight });
    });

    let path, distance, nodeVisits = 0, edgeTraversals = 0;

    if (mode === 'bfs') {
      const visited = new Set([fromId]);
      const parent = { [fromId]: null };
      const queue = [fromId];
      nodeVisits++;

      while (queue.length) {
        const cur = queue.shift();
        if (cur === toId) break;

        for (const nb of adj[cur] || []) {
          edgeTraversals++;
          if (!visited.has(nb.to)) {
            visited.add(nb.to);
            parent[nb.to] = cur;
            queue.push(nb.to);
            nodeVisits++;
          }
        }
      }

      path = [];
      let cur = toId;
      while (cur !== null && cur !== undefined) { path.unshift(cur); cur = parent[cur]; }
      if (path[0] !== fromId) path = [];

      distance = 0;
      for (let i = 0; i < path.length - 1; i++) {
        const e = edges.find(e =>
          (e.from === path[i] && e.to === path[i + 1]) ||
          (e.to === path[i] && e.from === path[i + 1]));
        if (e) distance += e.weight;
      }

    } else {
      const INF = Infinity;
      const dist = {};
      const parent = {};
      const vis = new Set();
      nodes.forEach(n => { dist[n.id] = INF; parent[n.id] = null; });
      dist[fromId] = 0;

      const heap = [[0, fromId]];
      const push = (d, id) => { heap.push([d, id]); heap.sort((a, b) => a[0] - b[0]); };

      while (heap.length) {
        const [d, u] = heap.shift();
        if (vis.has(u)) continue;
        vis.add(u);
        nodeVisits++;
        if (u === toId) break;

        for (const nb of adj[u] || []) {
          edgeTraversals++;
          const nd = d + nb.w;
          if (nd < dist[nb.to]) {
            dist[nb.to] = nd;
            parent[nb.to] = u;
            push(nd, nb.to);
          }
        }
      }

      path = [];
      let cur = toId;
      while (cur !== null && cur !== undefined) { path.unshift(cur); cur = parent[cur]; }
      if (path[0] !== fromId) path = [];

      distance = dist[toId] === INF ? 0 : dist[toId];
    }
    dist_meters = nodes[0].floor == "campus" ? distance : distance * 3 / 200;
    console.log(dist_meters)
    return {
      path: path.map(id => nodes.find(n => n.id === id)?.name || id),
      path_ids: path,
      distance_meters: Math.round(dist_meters),
      walk_time_seconds: Math.round(dist_meters / 1.2),
      mode,
      complexity: {
        node_visits: nodeVisits,
        edge_traversals: edgeTraversals,
        cache_hit: false
      }
    };
  },

  async reachable(fromId) {
    const activeGraph = activeGraphData();
    const adj = {};
    activeGraph.nodes.forEach(n => { adj[n.id] = []; });
    activeGraph.edges.forEach(e => {
      adj[e.from].push(e.to);
      adj[e.to].push(e.from);
    });

    const visited = new Set([fromId]);
    const queue = [fromId];
    let edgeTraversals = 0;

    while (queue.length) {
      const cur = queue.shift();
      for (const nb of adj[cur] || []) {
        edgeTraversals++;
        if (!visited.has(nb)) {
          visited.add(nb);
          queue.push(nb);
        }
      }
    }
    visited.delete(fromId);

    const ids = [...visited];
    return {
      from: activeGraph.nodes.find(n => n.id === fromId)?.name || fromId,
      reachable_ids: ids,
      reachable: ids.map(id => activeGraph.nodes.find(n => n.id === id)?.name || id),
      count: ids.length,
      complexity: {
        node_visits: ids.length + 1,
        edge_traversals: edgeTraversals
      }
    };
  },

  async setLocation(name) {
    return { current_location: name, status: 'ok' };
  }
};

//  API FACADE
const API = {
  async getGraph() {
    if (MOCK_MODE) return MockAPI.getGraph();
    const r = await fetch(`${API_BASE}/graph`);
    return r.json();
  },

  async shortest(from, to, mode) {
    if (MOCK_MODE) return MockAPI.shortest(from, to, mode);
    const url = `${API_BASE}/shortest?from=${encodeURIComponent(from)}&to=${encodeURIComponent(to)}&mode=${mode}`;
    const r = await fetch(url);
    return r.json();
  },

  async reachable(from) {
    if (MOCK_MODE) return MockAPI.reachable(from);
    const r = await fetch(`${API_BASE}/reachable?from=${encodeURIComponent(from)}`);
    return r.json();
  },

  async setLocation(name) {
    if (MOCK_MODE) return MockAPI.setLocation(name);
    const r = await fetch(`${API_BASE}/set-location`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ location: name })
    });
    return r.json();
  }
};

//  Cytoscape Style
function cytoscapeStyle() {
  return [
    {
      selector: 'node.map-node',
      style: {
        width: 'data(size)',
        height: 'data(size)',
        'background-color': 'data(color)',
        'border-width': 2,
        'border-color': '#ffffff',
        label: 'data(screenLabel)',
        color: '#111827',
        'font-family': 'DM Mono, monospace',
        'font-size': 'data(fontSize)',
        'min-zoomed-font-size': 8,
        'text-background-color': '#ffffff',
        'text-background-opacity': 0.9,
        'text-background-padding': 'data(labelPadding)',
        'text-margin-y': -12,
        'text-valign': 'top',
        'text-halign': 'center',
        'z-index': 20
      }
    },
    { selector: 'node[type="internal"]', style: { width: 26, height: 26, label: '' } },
    { selector: 'node[type="campus"]', style: { width: 38, height: 38, 'border-width': 3 } },
    { selector: 'node[type="stairs"]', style: { shape: 'diamond' } },
    { selector: 'node[type="elevator"]', style: { shape: 'round-rectangle' } },
    { selector: 'node[type="wc_m"]', style: { shape: 'round-rectangle', 'background-color': TYPE_COLOR.wc_m, 'border-color': '#90CAF9', 'border-width': 3 } },
    { selector: 'node[type="wc_f"]', style: { shape: 'round-rectangle', 'background-color': TYPE_COLOR.wc_f, 'border-color': '#F48FB1', 'border-width': 3 } },
    {
      selector: 'edge',
      style: {
        width: 8,
        'line-color': '#0F172A',
        opacity: 0.72,
        'curve-style': 'straight',
        'target-arrow-shape': 'none',
        'z-index': 10
      }
    },
    { selector: 'edge[floor="campus"]', style: { width: 4, 'line-color': '#285C4D', opacity: 0.82 } },
    { selector: '.hidden-floor', style: { display: 'none' } },
    { selector: 'node.highlighted', style: { 'border-color': '#F59E0B', 'border-width': 8, 'z-index': 50 } },
    { selector: 'node.start', style: { 'background-color': '#16A34A', 'border-width': 10, 'z-index': 60 } },
    { selector: 'node.end', style: { 'background-color': '#2563EB', 'border-width': 10, 'z-index': 60 } },
    { selector: 'node.live', style: { 'border-color': '#F472B6', 'border-width': 8 } },
    { selector: 'node.reachable', style: { 'border-color': '#10B981', 'border-width': 6 } },
    { selector: 'node.dimmed', style: { opacity: 0.18 } },
    { selector: 'edge.path-edge', style: { 'line-color': '#FBBF24', width: 18, opacity: 1, 'z-index': 40 } },
    { selector: 'edge.dimmed', style: { opacity: 0.08 } }
  ];
}

// Converting loaded graph data into Cytoscape elems.
function makeGraphElements(data) {
  const nodes = data.nodes.map(node => ({
    data: {
      id: node.id,
      floor: node.floor,
      label: node.label,
      displayLabel: node.label === 'x' ? '' : node.label,
      screenLabel: '',
      fontSize: 34,
      labelPadding: 8,
      type: node.type,
      color: TYPE_COLOR[node.type] || TYPE_COLOR.room,
      size: node.type === 'internal' ? 26 : 54
    },
    classes: 'map-node',
    position: { x: node.x, y: node.y },
    selectable: false,
    grabbable: false
  }));

  const edges = data.edges.map((edge, index) => ({
    data: {
      id: `edge-${index}`,
      source: edge.from,
      target: edge.to,
      weight: edge.weight,
      floor: edge.floor
    },
    selectable: false
  }));

  return [...nodes, ...edges];
}

// Creating the Cytoscape map and binding it to the floor image layer.
// Pan and Zoom are the only things allowed
async function initGraph() {
  graphData = await API.getGraph();

  cy = cytoscape({
    container: document.getElementById('cy'),
    elements: makeGraphElements(graphData),
    style: cytoscapeStyle(),
    layout: { name: 'preset' },
    minZoom: 0.04,
    maxZoom: 3,
    wheelSensitivity: 0.25,
    userPanningEnabled: true,
    userZoomingEnabled: true,
    boxSelectionEnabled: false
  });

  cy.container().style.backgroundImage = 'none';
  cy.nodes('.map-node').ungrabify();
  cy.on('pan zoom resize', () => {
    syncFloorBackground();
    updateVisibleLabels();
  });
  updateModeText();
  applyFloorFilter(currentFloor);
  populateSelects();
  updateNodeCount();
}

// Internal nodes hidden
function visibleRoomNodes() {
  return activeGraphData().nodes.filter(node => node.label !== 'x');
}

// Filling every sidebar select after graph data has loaded.
function populateSelects() {
  populateRouteSelect('fromSelect', 'fromFloorSelect', '- select origin -');
  populateRouteSelect('toSelect', 'toFloorSelect', '- select destination -');

  ['reachableSelect', 'liveSelect'].forEach(id => {
    const select = document.getElementById(id);
    const firstOption = select.querySelector('option');
    select.innerHTML = '';
    select.appendChild(firstOption);

    visibleRoomNodes().forEach(node => {
      const option = document.createElement('option');
      option.value = node.id;
      option.textContent = currentView === 'campus'
        ? node.name
        : `[${FLOORS[node.floor].name}] ${node.name}`;
      select.appendChild(option);
    });
  });
}

// Filling one route room select based on its floor select.
function populateRouteSelect(selectId, floorSelectId, placeholder) {
  const select = document.getElementById(selectId);
  const floor = document.getElementById(floorSelectId).value;
  const rooms = currentView === 'campus'
    ? visibleRoomNodes()
    : visibleRoomNodes().filter(node => node.floor === floor);

  select.innerHTML = '';
  const placeholderOption = document.createElement('option');
  placeholderOption.value = '';
  placeholderOption.textContent = rooms.length ? placeholder : '- no rooms loaded -';
  select.appendChild(placeholderOption);

  rooms.forEach(node => {
    const option = document.createElement('option');
    option.value = node.id;
    option.textContent = node.name;
    select.appendChild(option);
  });
}

// Key to Text
function floorLabel(floor) {
  return FLOORS[floor]?.name || floor;
}

// Updating the sidebar text and legend for the selected map mode.
function updateModeText() {
  const isCampus = currentView === 'campus';

  document.body.classList.toggle('campus-mode', isCampus);
  document.title = isCampus ? 'Campus Navigator - AUC Campus' : 'SSE Navigator - AUC Campus';
  document.getElementById('logoIcon').textContent = isCampus ? 'AUC' : 'SSE';
  document.getElementById('logoTitle').textContent = isCampus ? 'Campus Navigator' : 'SSE Navigator';
  document.getElementById('logoSub').textContent = isCampus
    ? 'AUC Campus Map'
    : 'AUC - School of Sciences & Engineering';

  document.getElementById('floorPanel').style.display = isCampus ? 'none' : '';
  document.getElementById('phoneLocationBtn').style.display = isCampus ? '' : 'none';
  document.getElementById('legendRoom').innerHTML = isCampus
    ? '<span class="leg-dot" style="background:#187B63"></span>Campus location'
    : '<span class="leg-dot" style="background:#3B6FE0"></span>Room / Label';
  document.getElementById('legendInternal').style.display = isCampus ? 'none' : '';
  document.getElementById('legendStairs').style.display = isCampus ? 'none' : '';
  document.getElementById('legendElevator').style.display = isCampus ? 'none' : '';
  document.getElementById('legendEdge').innerHTML = isCampus
    ? '<span class="leg-sq stairs-sq"></span>Walk path'
    : '<span class="leg-sq stairs-sq"></span>Graph edge';
  document.getElementById('legendPath').innerHTML = isCampus
    ? '<span class="leg-sq path-sq"></span>Active route'
    : '<span class="leg-sq path-sq"></span>Active path';

  document.querySelectorAll('.mode-btn').forEach(button => {
    button.classList.toggle('active', button.dataset.view === currentView);
  });
}

// Updating the count in the top bar for the visible floor.
function updateNodeCount() {
  const nodes = cy.nodes('.map-node').filter(node => !node.hasClass('hidden-floor')).length;
  const edges = cy.edges().filter(edge => !edge.hasClass('hidden-floor')).length;
  document.getElementById('nodeCount').textContent = `${nodes} nodes - ${edges} edges`;
}

// Moving the correct floor image so it stays (was issue).
function syncFloorBackground() {
  const info = FLOORS[currentFloor];
  const pan = cy.pan();
  const zoom = cy.zoom();

  document.querySelectorAll('.floor-image').forEach(image => {
    const isCurrent = image.dataset.floor === currentFloor;
    const floorInfo = FLOORS[image.dataset.floor];

    image.width = floorInfo.width;
    image.height = floorInfo.height;
    image.style.display = isCurrent ? 'block' : 'none';
    image.style.transform = `translate(${pan.x}px, ${pan.y}px) scale(${zoom})`;
  });

  cy.container().style.backgroundImage = 'none';
}

// Checking whether two rendered label rectangles collide.
// (to hide labels before they overlap).
function boxesOverlap(a, b) {
  return !(a.right < b.left || a.left > b.right || a.bottom < b.top || a.top > b.bottom);
}

// Giving imp nodes first chance to show their label.
// Start/end and stairs are prioritized over normal room labels.
function labelPriority(node) {
  if (node.hasClass('start') || node.hasClass('end')) return 0;
  if (node.data('type') === 'stairs' || node.data('type') === 'elevator') return 1;
  if (node.hasClass('highlighted') || node.hasClass('reachable')) return 2;
  return 3;
}

// Showing only labels that fit at the current zoom.
// This keeps the map readable when many rooms are close together.
function updateVisibleLabels() {
  const zoom = cy.zoom();
  let labelBase = 13;
  if (currentView === 'campus') {
    labelBase = 16;
  }
  const fontSize = Math.max(18, Math.min(48, labelBase / zoom));
  const padding = Math.max(4, Math.min(12, 4 / zoom));
  const usedBoxes = [];

  cy.nodes('.map-node').forEach(node => {
    node.data('fontSize', fontSize);
    node.data('labelPadding', padding);
    node.data('screenLabel', '');
  });

  if (zoom < 0.16) return;

  const labeledNodes = cy.nodes('.map-node').filter(node =>
    !node.hasClass('hidden-floor') && node.data('displayLabel'));

  labeledNodes.sort((a, b) => labelPriority(a) - labelPriority(b)).forEach(node => {
    const label = node.data('displayLabel');
    const pos = node.renderedPosition();
    const width = label.length * 7.2 + 14;
    const height = 18;
    const box = {
      left: pos.x - width / 2,
      right: pos.x + width / 2,
      top: pos.y - 32,
      bottom: pos.y - 32 + height
    };

    if (usedBoxes.some(used => boxesOverlap(box, used))) return;

    node.data('screenLabel', label);
    usedBoxes.push(box);
  });
}

// Returns the Cytoscape elements that belong to one floor.
function floorCollection(floor) {
  return cy.elements().filter(element => element.data('floor') === floor);
}

// Fitting the camera to the selected floor or to the path on that floor.
// Uses image bounds otherwise
function fitFloor(floor) {
  const floorPath = activePathIds.filter(id => floorFromId(id) === floor);
  if (floorPath.length > 0) {
    zoomToPath(floorPath);
    return;
  }

  const info = FLOORS[floor];
  cy.fit({
    x1: 0,
    y1: 0,
    x2: info.width,
    y2: info.height
  }, 30);
}

// Showing one floor and hiding the other floors.
// It also refreshes the matching PNG and labels.
function applyFloorFilter(floor) {
  currentFloor = floor;
  document.getElementById('floorBadge').textContent =
    floor === 'campus' ? 'Campus Map' : `${floorLabel(floor)} Floor`;

  cy.elements().forEach(element => {
    if (element.data('floor') === floor) {
      element.removeClass('hidden-floor');
    } else {
      element.addClass('hidden-floor');
    }
  });

  updateNodeCount();
  syncFloorBackground();
  updateVisibleLabels();
  setTimeout(() => {
    if (floor !== currentFloor) return;
    fitFloor(floor);
    syncFloorBackground();
    updateVisibleLabels();
  }, 50);
}

// Removing path, reachable, and dimmed styling from the map.
// The current floor stays selected after clearing.
function clearHighlights() {
  activePathIds = [];
  activePathSegments = [];
  cy.nodes('.map-node').removeClass('highlighted start end reachable dimmed');
  cy.edges().removeClass('path-edge dimmed');
  document.getElementById('resultCard').style.display = 'none';
  document.getElementById('pathFloorControls').innerHTML = '';
  applyFloorFilter(currentFloor);
}

// Fitting the camera tightly around a path.
// This is used after finding a route and by the reset button.
function zoomToPath(pathIds) {
  const collection = cy.collection(pathIds.map(id => cy.getElementById(id)));
  cy.fit(collection, 120);
}

// Marking all path nodes and edges on the map.
// Start and end get stronger styling than the middle nodes.
function highlightPath(pathIds) {
  pathIds.forEach((id, index) => {
    const node = cy.getElementById(id);
    if (node.empty()) return;

    if (index === 0) node.addClass('start');
    else if (index === pathIds.length - 1) node.addClass('end');
    else node.addClass('highlighted');
  });

  for (let i = 0; i < pathIds.length - 1; i++) {
    const a = pathIds[i];
    const b = pathIds[i + 1];
    cy.edges().forEach(edge => {
      const source = edge.data('source');
      const target = edge.data('target');
      if ((source === a && target === b) || (source === b && target === a)) {
        edge.addClass('path-edge');
      }
    });
  }
}

// Adding floor jump buttons when a path crosses floors.
function updatePathFloorButtons(pathIds) {
  const holder = document.getElementById('pathFloorControls');
  if (currentView === 'campus') {
    holder.innerHTML = '';
    return;
  }

  const floors = [...new Set(pathIds.map(id => floorFromId(id)))];
  holder.innerHTML = '';

  if (floors.length <= 1) return;

  floors.forEach(floor => {
    const button = document.createElement('button');
    button.className = 'map-action-btn';
    button.textContent = `Go to ${floorLabel(floor)}`;
    button.addEventListener('click', () => {
      setActiveFloorButton(floor);
      applyFloorFilter(floor);
    });
    holder.appendChild(button);
  });
}

// Updating the active floor tab in the sidebar.
// The map can change floors from buttons or from a path result.
function setActiveFloorButton(floor) {
  document.querySelectorAll('.floor-btn').forEach(button => {
    button.classList.toggle('active', button.dataset.floor === floor);
  });
}

// Switching between the SSE floor maps and the campus map.
function setActiveView(view) {
  currentView = view;
  currentFloor = view === 'campus' ? 'campus' : 'second';
  activePathIds = [];
  activePathSegments = [];

  cy.nodes('.map-node').removeClass('highlighted start end reachable dimmed');
  cy.edges().removeClass('path-edge dimmed');
  document.getElementById('resultCard').style.display = 'none';
  document.getElementById('pathFloorControls').innerHTML = '';

  updateModeText();
  setActiveFloorButton(currentFloor);
  if (currentView === 'sse') {
    document.getElementById('fromFloorSelect').value = currentFloor;
    document.getElementById('toFloorSelect').value = currentFloor;
  }
  populateSelects();
  applyFloorFilter(currentFloor);
}

// Pathfinding

// ─────────────────────────────────────────────────────────────────────────────
//  CROSS-FLOOR ROUTING HELPERS
// ─────────────────────────────────────────────────────────────────────────────

// Runs Dijkstra from fromId and returns the nearest stairs/elevator on
// that floor, together with the reconstructed path to it.
function findNearestTransition(fromId, floor, nodes, edges) {
  const floorNodes = nodes.filter(n => n.floor === floor);
  const transitionNodes = floorNodes.filter(n => n.type === 'stairs' || n.type === 'elevator');
  if (transitionNodes.length === 0) return null;

  const adj = {};
  floorNodes.forEach(n => { adj[n.id] = []; });
  edges.filter(e => e.floor === floor).forEach(e => {
    if (adj[e.from]) adj[e.from].push({ to: e.to, w: e.weight });
    if (adj[e.to])   adj[e.to].push({ to: e.from, w: e.weight });
  });

  const INF = Infinity;
  const dist = {}, parent = {};
  const vis = new Set();
  floorNodes.forEach(n => { dist[n.id] = INF; parent[n.id] = null; });
  dist[fromId] = 0;

  const heap = [[0, fromId]];
  const push = (d, id) => { heap.push([d, id]); heap.sort((a, b) => a[0] - b[0]); };

  while (heap.length) {
    const [d, u] = heap.shift();
    if (vis.has(u)) continue;
    vis.add(u);
    for (const nb of adj[u] || []) {
      const nd = d + nb.w;
      if (nd < dist[nb.to]) { dist[nb.to] = nd; parent[nb.to] = u; push(nd, nb.to); }
    }
  }

  let bestNode = null, bestDist = INF;
  transitionNodes.forEach(n => {
    if (dist[n.id] < bestDist) { bestDist = dist[n.id]; bestNode = n; }
  });
  if (!bestNode) return null;

  // Reconstruct path to the best transition node.
  const path = [];
  let cur = bestNode.id;
  while (cur !== null && cur !== undefined) { path.unshift(cur); cur = parent[cur]; }
  if (path[0] !== fromId) return null;

  return { node: bestNode, path, distance: bestDist };
}

// Given a stair/elevator label (e.g. "ST03") find its counterpart on another floor.
function findMatchingTransition(label, targetFloor, nodes) {
  return nodes.find(n => n.floor === targetFloor && n.label === label) || null;
}

// Dijkstra confined to a single floor; returns { path, distance } or null.
function runDijkstraOnFloor(fromId, toId, floor, nodes, edges) {
  const floorNodes = nodes.filter(n => n.floor === floor);
  const adj = {};
  floorNodes.forEach(n => { adj[n.id] = []; });
  edges.filter(e => e.floor === floor).forEach(e => {
    if (adj[e.from]) adj[e.from].push({ to: e.to, w: e.weight });
    if (adj[e.to])   adj[e.to].push({ to: e.from, w: e.weight });
  });

  const INF = Infinity;
  const dist = {}, parent = {};
  const vis = new Set();
  floorNodes.forEach(n => { dist[n.id] = INF; parent[n.id] = null; });
  dist[fromId] = 0;

  const heap = [[0, fromId]];
  const push = (d, id) => { heap.push([d, id]); heap.sort((a, b) => a[0] - b[0]); };

  while (heap.length) {
    const [d, u] = heap.shift();
    if (vis.has(u)) continue;
    vis.add(u);
    if (u === toId) break;
    for (const nb of adj[u] || []) {
      const nd = d + nb.w;
      if (nd < dist[nb.to]) { dist[nb.to] = nd; parent[nb.to] = u; push(nd, nb.to); }
    }
  }

  const path = [];
  let cur = toId;
  while (cur !== null && cur !== undefined) { path.unshift(cur); cur = parent[cur]; }
  if (path[0] !== fromId) return null;

  return { path, distance: dist[toId] === INF ? null : dist[toId] };
}

// Orchestrates a cross-floor path: origin → nearest transition → destination.
async function findCrossFloorPath(fromId, toId, fromFloor, toFloor) {
  const data = sseGraphData;

  // Segment 1: find nearest stair/elevator from the origin on the origin floor.
  const transition = findNearestTransition(fromId, fromFloor, data.nodes, data.edges);
  if (!transition) {
    alert('No stairs or elevator is reachable from this room.');
    return;
  }

  // Find the same stair/elevator on the destination floor.
  const matchingNode = findMatchingTransition(transition.node.label, toFloor, data.nodes);
  if (!matchingNode) {
    alert(`Could not find ${transition.node.label} on the ${floorLabel(toFloor)} floor.`);
    return;
  }

  // Segment 2: route from the matched transition to the destination.
  const seg2 = runDijkstraOnFloor(matchingNode.id, toId, toFloor, data.nodes, data.edges);
  if (!seg2 || seg2.path.length === 0) {
    alert('No path found from the staircase/elevator to the destination on that floor.');
    return;
  }

  const seg1Ids = transition.path;
  const seg2Ids = seg2.path;
  const totalDist = Math.round((transition.distance || 0) + (seg2.distance || 0));

  activePathSegments = [
    { floor: fromFloor, pathIds: seg1Ids },
    { floor: toFloor,   pathIds: seg2Ids }
  ];
  // Combine for any code that still uses activePathIds (e.g. reset view).
  activePathIds = [...seg1Ids, ...seg2Ids];

  // Paint segment 1 on the origin floor.
  highlightPath(seg1Ids);
  setActiveFloorButton(fromFloor);
  applyFloorFilter(fromFloor);
  updatePathFloorButtonsMulti(activePathSegments);
  showResultCrossFloor(seg1Ids, seg2Ids, totalDist, transition.node.label, fromFloor, toFloor);
}

// Builds floor-switch buttons that re-paint only the segment for each floor.
function updatePathFloorButtonsMulti(segments) {
  const holder = document.getElementById('pathFloorControls');
  holder.innerHTML = '';

  segments.forEach(segment => {
    const button = document.createElement('button');
    button.className = 'map-action-btn';
    button.textContent = `${floorLabel(segment.floor)} Floor`;
    button.addEventListener('click', () => {
      cy.nodes('.map-node').removeClass('highlighted start end reachable dimmed');
      cy.edges().removeClass('path-edge dimmed');
      highlightPath(segment.pathIds);
      setActiveFloorButton(segment.floor);
      applyFloorFilter(segment.floor);
    });
    holder.appendChild(button);
  });
}

// Result card for cross-floor paths.
function showResultCrossFloor(seg1Ids, seg2Ids, totalDist, transitionLabel, fromFloor, toFloor) {
  document.getElementById('resultCard').style.display  = 'block';
  document.querySelector('#resultCard .result-header').style.display = 'none';
  document.getElementById('pathLabel').style.display   = 'block';
  document.getElementById('resultStats').style.display = 'none';

  document.getElementById('statDist').textContent  = totalDist;
  document.getElementById('statHops').textContent  = Math.max(0, seg1Ids.length + seg2Ids.length - 2);
  document.getElementById('statMode').textContent  = 'DIJ';

  const trail = document.getElementById('pathTrail');
  trail.innerHTML = '';

  const addTrailNode = (id, cls) => {
    const node  = sseGraphData.nodes.find(n => n.id === id);
    const label = node?.name || id;
    const item  = document.createElement('span');
    item.className = `trail-node ${cls}`;
    item.textContent = label;
    item.title = label;
    trail.appendChild(item);
  };

  const addArrow = () => {
    const arrow = document.createElement('span');
    arrow.className = 'trail-arrow';
    arrow.textContent = '>';
    trail.appendChild(arrow);
  };

  // Segment 1
  seg1Ids.forEach((id, i) => {
    addTrailNode(id, i === 0 ? 'start' : '');
    if (i < seg1Ids.length - 1) addArrow();
  });

  // Floor-change badge
  const typeIcon = transitionLabel.startsWith('ET') ? '🛗' : '🪜';
  const badge = document.createElement('span');
  badge.className = 'trail-floor-change';
  badge.textContent = `${typeIcon} ${transitionLabel}  ›  ${floorLabel(toFloor)} Floor`;
  trail.appendChild(badge);

  // Segment 2
  seg2Ids.forEach((id, i) => {
    if (i === 0) addArrow();
    addTrailNode(id, i === seg2Ids.length - 1 ? 'end' : '');
    if (i < seg2Ids.length - 1) addArrow();
  });

  setComplexityReport('');
}

// On mobile, close 'route'  after  path is found.
function closeMobileRoutePanel() {
  if (window.innerWidth > 768) return;

  const sidebar = document.querySelector('.sidebar');
  const routeToggle = document.getElementById('routeToggleBtn');

  sidebar.classList.remove('mobile-open');
  routeToggle.textContent = 'Route';
}

// Finds the nearest bathroom of the selected gender on the current floor using
// Dijkstra from the live location (or the selected "From" room as fallback).
// Only works in SSE mode; campus mode has no bathroom data.
async function findNearestBathroom() {
  if (currentView === 'campus') {
    alert('Bathroom finder is only available in SSE Building mode.');
    return;
  }

  // Resolve origin: prefer live location, fall back to the From select.
  const originId = liveLocationId || document.getElementById('fromSelect').value;
  if (!originId) {
    alert('Please set your live location (or select an origin room) so we know where you are.');
    return;
  }

  // Which floor the origin is on — must match current floor view.
  const originFloor = floorFromId(originId);

  // Resolve chosen gender from the active bathroom option button.
  const activeOption = document.querySelector('.bathroom-option.active');
  const gender = activeOption ? activeOption.dataset.gender : 'M';
  const targetType = gender === 'F' ? 'wc_f' : 'wc_m';

  const data = sseGraphData;
  const floorNodes = data.nodes.filter(n => n.floor === originFloor);
  const bathroomNodes = floorNodes.filter(n => n.type === targetType);

  if (bathroomNodes.length === 0) {
    alert(`No ${gender === 'F' ? "women's" : "men's"} bathrooms found on the ${floorLabel(originFloor)} floor.`);
    return;
  }

  // Build adjacency list for Dijkstra confined to this floor.
  const adj = {};
  floorNodes.forEach(n => { adj[n.id] = []; });
  data.edges.filter(e => e.floor === originFloor).forEach(e => {
    if (adj[e.from]) adj[e.from].push({ to: e.to, w: e.weight });
    if (adj[e.to])   adj[e.to].push({ to: e.from, w: e.weight });
  });

  // Dijkstra from the origin.
  const INF = Infinity;
  const dist = {}, parent = {};
  const vis = new Set();
  floorNodes.forEach(n => { dist[n.id] = INF; parent[n.id] = null; });
  dist[originId] = 0;

  const heap = [[0, originId]];
  const push = (d, id) => { heap.push([d, id]); heap.sort((a, b) => a[0] - b[0]); };

  while (heap.length) {
    const [d, u] = heap.shift();
    if (vis.has(u)) continue;
    vis.add(u);
    for (const nb of adj[u] || []) {
      const nd = d + nb.w;
      if (nd < dist[nb.to]) { dist[nb.to] = nd; parent[nb.to] = u; push(nd, nb.to); }
    }
  }

  // Pick the bathroom with the smallest distance.
  let bestNode = null, bestDist = INF;
  bathroomNodes.forEach(n => {
    if (dist[n.id] < bestDist) { bestDist = dist[n.id]; bestNode = n; }
  });

  if (!bestNode || bestDist === INF) {
    alert('Could not find a reachable bathroom on this floor.');
    return;
  }

  // Reconstruct path.
  const path = [];
  let cur = bestNode.id;
  while (cur !== null && cur !== undefined) { path.unshift(cur); cur = parent[cur]; }
  if (path[0] !== originId) {
    alert('Could not reconstruct a path to the nearest bathroom.');
    return;
  }

  clearHighlights();
  activePathIds = path;
  activePathSegments = [{ floor: originFloor, pathIds: path }];
  highlightPath(path);
  updatePathFloorButtons(path);
  setActiveFloorButton(originFloor);
  applyFloorFilter(originFloor);

  const genderLabel = gender === 'F' ? "Women's" : "Men's";
  showResult({
    path_ids: path,
    distance_meters: Math.round(bestDist * 3 / 200),
    walk_time_seconds: Math.round(bestDist * 3 / 200 / 1.2),
    mode: 'dijkstra',
    complexity: { node_visits: vis.size, edge_traversals: 0, cache_hit: false },
    _title: `Nearest ${genderLabel} Bathroom`
  });

  // Update result card title to clarify this is a bathroom route.
  document.querySelector('#resultCard .result-header').style.display = 'flex';
  document.getElementById('resultTitle').textContent = `Nearest ${genderLabel} Bathroom`;
  document.getElementById('resultStats').style.display = 'grid';
  document.getElementById('pathLabel').style.display = 'none';

  closeMobileRoutePanel();
}

// Reading the selected rooms, asking for a path, and drawing it.
// The UI accepts server ids directly, so no name matching is needed here.
async function findPath() {
  const fromId = document.getElementById('fromSelect').value;
  const toId = document.getElementById('toSelect').value;
  if (!fromId || !toId) { alert('Please select both origin and destination.'); return; }
  if (fromId === toId) { alert('Origin and destination are the same.'); return; }

  clearHighlights();

  const fromFloor = floorFromId(fromId);
  const toFloor   = floorFromId(toId);

  // Campus mode and same-floor routes use the standard single-segment flow.
  if (currentView === 'campus' || fromFloor === toFloor) {
    const result = await API.shortest(fromId, toId, PATHFINDING_MODE);
    const pathIds = result.path_ids;
    if (pathIds.length === 0) { alert('No path found.'); return; }

    activePathIds = pathIds;
    activePathSegments = [{ floor: fromFloor, pathIds }];
    highlightPath(pathIds);
    updatePathFloorButtons(pathIds);

    const firstFloor = floorFromId(pathIds[0]);
    setActiveFloorButton(firstFloor);
    applyFloorFilter(firstFloor);
    showResult({ ...result, path_ids: pathIds });
  } else {
    // Different floors: route to nearest stairs/elevator then continue on new floor.
    await findCrossFloorPath(fromId, toId, fromFloor, toFloor);
  }

  closeMobileRoutePanel();
}

// Filling the result card with the path 
function showResult(r) {
  document.getElementById('resultCard').style.display = 'block';
  document.querySelector('#resultCard .result-header').style.display = 'none';
  document.getElementById('pathLabel').style.display = 'block';
  document.getElementById('resultStats').style.display = 'grid';

  document.getElementById('statDist').textContent = r.distance_meters ?? '-';
  document.getElementById('statTime').textContent =
    r.walk_time_seconds ? `${Math.ceil(r.walk_time_seconds / 60)}m` : '-';
  document.getElementById('statHops').textContent = Math.max(0, r.path_ids.length - 1);
  document.getElementById('statMode').textContent = r.mode === 'bfs' ? 'BFS' : 'DIJ';

  const trail = document.getElementById('pathTrail');
  trail.innerHTML = '';

  r.path_ids.forEach((id, index) => {
    const node = activeGraphData().nodes.find(n => n.id === id);
    const label = node?.name || id;
    const item = document.createElement('span');

    item.className = 'trail-node' + (index === 0 ? ' start' : index === r.path_ids.length - 1 ? ' end' : '');
    item.textContent = label;
    item.title = label;
    trail.appendChild(item);

    if (index < r.path_ids.length - 1) {
      const arrow = document.createElement('span');
      arrow.className = 'trail-arrow';
      arrow.textContent = '>';
      trail.appendChild(arrow);
    }
  });

  const c = r.complexity || {};
  setComplexityReport(
    `visited: ${c.node_visits ?? '?'} nodes - ${c.edge_traversals ?? '?'} edges - cache: ${c.cache_hit ? 'HIT' : 'MISS'}`
  );
}

// Showing or hiding the complexity report from one flag.
// This makes it easy to remove the report before final demo if needed.
function setComplexityReport(text) {
  const bar = document.getElementById('complexityBar');
  const output = document.getElementById('compText');

  bar.style.display = SHOW_COMPLEXITY_REPORT ? 'flex' : 'none';
  output.textContent = SHOW_COMPLEXITY_REPORT ? text : '';
}

//  REACHABILITY
// Showing reachable nodes if the boolean flag is enabled.
// It is normally hidden because inside a building you can access anywhere.
async function showReachable() {
  if (!SHOW_REACHABLE_FROM) return;

  const fromId = document.getElementById('reachableSelect').value;
  if (!fromId) { alert('Select a location first.'); return; }
  clearHighlights();

  const result = await API.reachable(fromId);
  const reachableIds = normalizePathIds(result.reachable_ids);

  cy.nodes('.map-node').addClass('dimmed');
  cy.edges().addClass('dimmed');
  cy.getElementById(fromId).removeClass('dimmed').addClass('start');

  reachableIds.forEach(id => cy.getElementById(id).removeClass('dimmed').addClass('reachable'));

  const reachSet = new Set([fromId, ...reachableIds]);
  cy.edges().forEach(edge => {
    if (reachSet.has(edge.data('source')) && reachSet.has(edge.data('target'))) {
      edge.removeClass('dimmed');
    }
  });

  document.getElementById('resultCard').style.display = 'block';
  document.querySelector('#resultCard .result-header').style.display = 'flex';
  document.getElementById('pathLabel').style.display = 'none';
  document.getElementById('resultTitle').textContent = `Reachable from: ${result.from}`;
  document.getElementById('resultStats').style.display = 'grid';
  document.getElementById('statDist').textContent = '-';
  document.getElementById('statTime').textContent = '-';
  document.getElementById('statHops').textContent = result.count;
  document.getElementById('statMode').textContent = 'BFS';
  document.getElementById('pathTrail').innerHTML = '';
  setComplexityReport(
    `visited: ${result.complexity?.node_visits ?? '?'} nodes - ${result.complexity?.edge_traversals ?? '?'} edges`
  );

  applyFloorFilter(floorFromId(fromId));
}

//  LIVE LOCATION
// Marking a selected room as the user's current location.
// Server hook is here
async function setLiveLocation() {
  const id = document.getElementById('liveSelect').value;
  if (!id) { alert('Select a location first.'); return; }

  const node = activeGraphData().nodes.find(n => n.id === id);
  await API.setLocation(node.name);

  if (liveLocationId !== null) cy.getElementById(liveLocationId).removeClass('live');

  liveLocationId = id;
  cy.getElementById(id).addClass('live');
  document.getElementById('liveDot').classList.add('active');
  document.getElementById('liveLabel').textContent = node.name;
}

// Zooming around the center of the current map view.
// Used by the zoom buttons
function zoomBy(multiplier) {
  const box = cy.container().getBoundingClientRect();
  cy.zoom({
    level: cy.zoom() * multiplier,
    renderedPosition: { x: box.width / 2, y: box.height / 2 }
  });
}

// Wiring all buttons after the page and graph files are ready.
document.addEventListener('DOMContentLoaded', async () => {
  try {
    await initGraph();
  } catch (error) {
    document.getElementById('nodeCount').textContent = 'Could not load graph files';
    alert('Could not load the floor graph text files. Run the page from a local web server.');
    return;
  }

  const reachablePanel = document.getElementById('reachablePanel');
  if (reachablePanel) reachablePanel.style.display = SHOW_REACHABLE_FROM ? '' : 'none';

  // Opens and closes the mobile route menu.
  const sidebar = document.querySelector('.sidebar');
  const routeToggle = document.getElementById('routeToggleBtn');
  routeToggle.addEventListener('click', () => {
    const isOpen = sidebar.classList.toggle('mobile-open');
    routeToggle.textContent = isOpen ? 'Hide' : 'Route';
  });

  document.querySelectorAll('.floor-btn').forEach(button => {
    button.addEventListener('click', () => {
      currentView = 'sse';
      updateModeText();
      setActiveFloorButton(button.dataset.floor);
      applyFloorFilter(button.dataset.floor);
      populateSelects();
    });
  });

  document.querySelectorAll('.mode-btn').forEach(button => {
    button.addEventListener('click', () => setActiveView(button.dataset.view));
  });

  document.getElementById('bathroomBtn').addEventListener('click', () => {
    findNearestBathroom();
  });

  document.querySelectorAll('.bathroom-option').forEach(option => {
    option.addEventListener('click', event => {
      event.stopPropagation();
      document.querySelectorAll('.bathroom-option').forEach(item => {
        item.classList.remove('active');
      });
      option.classList.add('active');
    });
  });

  document.getElementById('fromFloorSelect').addEventListener('change', () => {
    populateRouteSelect('fromSelect', 'fromFloorSelect', '- select origin -');
  });
  document.getElementById('toFloorSelect').addEventListener('change', () => {
    populateRouteSelect('toSelect', 'toFloorSelect', '- select destination -');
  });

  document.getElementById('findBtn').addEventListener('click', findPath);
  document.getElementById('clearBtn').addEventListener('click', clearHighlights);
  document.getElementById('reachBtn').addEventListener('click', showReachable);
  document.getElementById('setLiveBtn').addEventListener('click', setLiveLocation);
  document.getElementById('phoneLocationBtn').addEventListener('click', async function updateToPhoneLocation() {
    const url = 'https://localhost:8080/get-location'; // Replace with public URL if desired

    // Campus image bounds and dimensions
    const IMG_WIDTH  = 899;
    const IMG_HEIGHT = 554;
    const TOP_LEFT_LAT  = 30.023181;  const TOP_LEFT_LNG  = 31.499336;
    const BOT_RIGHT_LAT = 30.016417;  const BOT_RIGHT_LNG = 31.501222;

    const LAT_SPAN = TOP_LEFT_LAT - BOT_RIGHT_LAT;  // degrees south across image
    const LNG_SPAN = BOT_RIGHT_LNG - TOP_LEFT_LNG;  // degrees east  across image

    try {
      const response = await fetch(url);
      if (!response.ok) throw new Error(`HTTP error! status: ${response.status}`);

      const data = await response.json();
      const lat = data.latitude;
      const lng = data.longitude;

      // Map lat/lng to pixel coordinates on 2scale.png.
      // Latitude decreases downward; longitude increases rightward.
      const px = ((lng - TOP_LEFT_LNG) / LNG_SPAN) * IMG_WIDTH;
      const py = ((TOP_LEFT_LAT - lat) / LAT_SPAN) * IMG_HEIGHT;

      // Find the campus node whose (x, y) position is closest to (px, py).
      const campusNodes = campusGraphData.nodes;
      let nearestNode = null;
      let nearestDist = Infinity;

      campusNodes.forEach(node => {
        const dx = node.x - px;
        const dy = node.y - py;
        const d  = Math.sqrt(dx * dx + dy * dy);
        if (d < nearestDist) {
          nearestDist = d;
          nearestNode = node;
        }
      });

      if (!nearestNode) {
        alert('Could not determine location — no campus nodes loaded.');
        return;
      }

      // Update live location to the nearest node.
      await API.setLocation(nearestNode.name);

      if (liveLocationId !== null) cy.getElementById(liveLocationId).removeClass('live');

      liveLocationId = nearestNode.id;
      cy.getElementById(nearestNode.id).addClass('live');
      document.getElementById('liveDot').classList.add('active');
      document.getElementById('liveLabel').textContent = nearestNode.name;

      // Sync the live-select dropdown to the matched node.
      const liveSelect = document.getElementById('liveSelect');
      if ([...liveSelect.options].some(o => o.value === nearestNode.id)) {
        liveSelect.value = nearestNode.id;
      }

    } catch (error) {
      console.error("There was a problem fetching the phone location:", error);
      alert('Could not fetch phone location. Check the server URL and try again.');
    }
  });
  document.getElementById('zoomInBtn').addEventListener('click', () => zoomBy(1.2));
  document.getElementById('zoomOutBtn').addEventListener('click', () => zoomBy(0.8));
  document.getElementById('resetViewBtn').addEventListener('click', () => {
    const activePathOnFloor = activePathIds.filter(id => floorFromId(id) === currentFloor);
    if (activePathOnFloor.length > 0) zoomToPath(activePathOnFloor);
    else fitFloor(currentFloor);
  });
  document.getElementById('resultClose').addEventListener('click', () => {
    document.getElementById('resultCard').style.display = 'none';
  });
});