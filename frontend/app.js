//  Config
const MOCK_MODE = true; // flip to false when connecting server
const API_BASE = 'http://localhost:8080/api';
const SHOW_COMPLEXITY_REPORT = true; // flip to false for user
const SHOW_REACHABLE_FROM = false; // unneeded since every room is reachable if in building

//  Floor Images
const FLOORS = {
  plaza:  { name: 'Plaza',  image: 'plaza.png',  width: 10235, height: 9274 },
  first:  { name: 'First',  image: 'first.png',  width: 10158, height: 8899 },
  second: { name: 'Second', image: 'second.png', width: 10283, height: 9298 }
};

const FLOOR_PREFIX = {
  plaza: 'plaza_',
  first: 'first_',
  second: 'sec_'
};

const TYPE_COLOR = {
  internal: '#607D8B',
  room: '#3B6FE0',
  stairs: '#7C3AED',
  elevator: '#009688',
  path: '#FFD600'
};

// Global State
let cy;
let graphData = { nodes: [], edges: [] };
let currentFloor = 'second';
let currentMode = 'bfs';
let liveLocationId = null;
let activePathIds = [];

//  Loading from the text files
async function loadTextFile(path) {
  const response = await fetch(path);
  if (!response.ok) throw new Error(`Could not load ${path}`);
  return response.text();
}

// Finding which floor a node id belongs to from its prefix.
function floorFromId(id) {
  if (id.startsWith('sec_')) return 'second';
  if (id.startsWith('first_')) return 'first';
  if (id.startsWith('plaza_')) return 'plaza';
  return 'second';
}

// Internal x nodes stay small while stairs and elevators get special shapes.
function nodeType(label) {
  if (label === 'x') return 'internal';
  if (label.startsWith('ST')) return 'stairs';
  if (label.startsWith('ET')) return 'elevator';
  return 'room';
}

// Reading sec_vertices.txt into node objects 
function parseVertices(text, floor) {
  const nodes = [];
  const lines = text.split(/\r?\n/);

  // Each line is: id x y label. The coordinates start at the image top-left.
  lines.forEach(line => {
    const parts = line.trim().split(/\s+/);
    if (parts.length < 4) return;

    const id = parts[0];
    const label = parts.slice(3).join(' ');
    const type = nodeType(label);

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

// Reading sec_edges.txt into undirected edges 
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

// Loading the second floor graph from the extracted text files.
// Plaza and first should be added
async function loadLocalGraph() {
  const vertexText = await loadTextFile('sec_vertices.txt');
  const edgeText = await loadTextFile('sec_edges.txt');

  return {
    nodes: parseVertices(vertexText, 'second'),
    edges: parseEdges(edgeText)
  };
}

//  MOCK API
const MockAPI = {
  async getGraph() {
    if (graphData.nodes.length === 0) graphData = await loadLocalGraph();
    return structuredClone(graphData);
  },

  async shortest(fromId, toId, mode) {
    const nodes = graphData.nodes;
    const edges = graphData.edges;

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

    return {
      path: path.map(id => nodes.find(n => n.id === id)?.name || id),
      path_ids: path,
      distance_meters: Math.round(distance),
      walk_time_seconds: Math.round(distance / 1.2),
      mode,
      complexity: {
        node_visits: nodeVisits,
        edge_traversals: edgeTraversals,
        cache_hit: false
      }
    };
  },

  async reachable(fromId) {
    const adj = {};
    graphData.nodes.forEach(n => { adj[n.id] = []; });
    graphData.edges.forEach(e => {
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
      from: graphData.nodes.find(n => n.id === fromId)?.name || fromId,
      reachable_ids: ids,
      reachable: ids.map(id => graphData.nodes.find(n => n.id === id)?.name || id),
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
    { selector: 'node[type="stairs"]', style: { shape: 'diamond' } },
    { selector: 'node[type="elevator"]', style: { shape: 'round-rectangle' } },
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
  applyFloorFilter(currentFloor);
  populateSelects();
  updateNodeCount();
}

// Internal nodes hidden
function visibleRoomNodes() {
  return graphData.nodes.filter(node => node.label !== 'x');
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
      option.textContent = `[${FLOORS[node.floor].name}] ${node.name}`;
      select.appendChild(option);
    });
  });
}

// Filling one route room select based on its floor select.
function populateRouteSelect(selectId, floorSelectId, placeholder) {
  const select = document.getElementById(selectId);
  const floor = document.getElementById(floorSelectId).value;
  const rooms = visibleRoomNodes().filter(node => node.floor === floor);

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
  const fontSize = Math.max(18, Math.min(44, 13 / zoom));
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
  document.getElementById('floorBadge').textContent = `${floorLabel(floor)} Floor`;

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

// Pathfinding

// Reading the selected rooms, asking for a path, and drawing it.
// The UI accepts server ids directly, so no name matching is needed here.
async function findPath() {
  const fromId = document.getElementById('fromSelect').value;
  const toId = document.getElementById('toSelect').value;
  if (!fromId || !toId) { alert('Please select both origin and destination.'); return; }
  if (fromId === toId) { alert('Origin and destination are the same.'); return; }

  clearHighlights();

  const result = await API.shortest(fromId, toId, currentMode);
  const pathIds = result.path_ids;
  if (pathIds.length === 0) { alert('No path found.'); return; }

  activePathIds = pathIds;
  highlightPath(pathIds);
  updatePathFloorButtons(pathIds);

  const firstFloor = floorFromId(pathIds[0]);
  setActiveFloorButton(firstFloor);
  applyFloorFilter(firstFloor);
  showResult({ ...result, path_ids: pathIds });
}

// Filling the result card with the path 
function showResult(r) {
  document.getElementById('resultCard').style.display = 'block';
  document.querySelector('#resultCard .result-header').style.display = 'none';
  document.getElementById('pathLabel').style.display = 'block';
  document.getElementById('resultStats').style.display = 'none';

  document.getElementById('statDist').textContent = r.distance_meters ?? '-';
  document.getElementById('statTime').textContent =
    r.walk_time_seconds ? `${Math.ceil(r.walk_time_seconds / 60)}m` : '-';
  document.getElementById('statHops').textContent = Math.max(0, r.path_ids.length - 1);
  document.getElementById('statMode').textContent = r.mode === 'bfs' ? 'BFS' : 'DIJ';

  const trail = document.getElementById('pathTrail');
  trail.innerHTML = '';

  r.path_ids.forEach((id, index) => {
    const node = graphData.nodes.find(n => n.id === id);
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

  const node = graphData.nodes.find(n => n.id === id);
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
    alert('Could not load sec_vertices.txt and sec_edges.txt. Run the page from a local web server.');
    return;
  }

  const reachablePanel = document.getElementById('reachablePanel');
  if (reachablePanel) reachablePanel.style.display = SHOW_REACHABLE_FROM ? '' : 'none';

  document.querySelectorAll('.floor-btn').forEach(button => {
    button.addEventListener('click', () => {
      setActiveFloorButton(button.dataset.floor);
      applyFloorFilter(button.dataset.floor);
    });
  });

  document.querySelectorAll('.algo-btn').forEach(button => {
    button.addEventListener('click', () => {
      document.querySelectorAll('.algo-btn').forEach(b => b.classList.remove('active'));
      button.classList.add('active');
      currentMode = button.dataset.mode;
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
