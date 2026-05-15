from math import sqrt

filename = "Second_Floor_SSE.gml"
prefix = "sec"

class Node:
    def __init__(self, id, x, y, label):
        self.id = id
        if (label == ""):
            self.label = "x"
        else:
            self.label = label
        self.x = x
        self.y = y
        
class Edge:
    def __init__(self, u, v):
        self.u = u
        self.v = v
        x1 = nodes[u].x
        x2 = nodes[v].x
        y1 = nodes[u].y
        y2 = nodes[v].y
        self.w = sqrt((x2 - x1)**2 + (y2 - y1)**2)
        
nodes = []
edges = []
adj_matrix = [[False for j in range(1000)] for i in range(1000)]

with open(filename, 'r') as input_file:
    line = input_file.readline().strip()
    while (line):
        if (line == "node"):
            line = input_file.readline()
            line = input_file.readline().strip().split()[1]
            id = line
            line = input_file.readline().strip().split()[1]
            label = line[1:-1]
            line = input_file.readline()
            line = input_file.readline()
            line = input_file.readline().strip().split()[1]
            x = line
            line = input_file.readline().strip().split()[1]
            y = line
            nodes.append(Node(int(id), float(x), float(y), label))
        elif (line == "edge"):
            line = input_file.readline()
            u = int(input_file.readline().strip().split()[1])
            v = int(input_file.readline().strip().split()[1])
            
            if (adj_matrix[u][v] or adj_matrix[v][u]):
                line = input_file.readline().strip()
                continue
            
            edges.append(Edge(u, v))
            edges.append(Edge(v, u))
            adj_matrix[u][v] = True
            adj_matrix[v][u] = True
            
        line = input_file.readline().strip()

with open(f"{prefix}_vertices.txt", 'w') as vertices_out:
    for i in range(len(nodes)):
        vertices_out.write(f"{f"{prefix}_" + str(nodes[i].id)} {nodes[i].x} {nodes[i].y} {nodes[i].label}\n")
        
with open(f"{prefix}_edges.txt", 'w') as edges_out:
    for i in range(len(edges)):
        edges_out.write(f"{f"{prefix}_" + str(edges[i].u)} {f"{prefix}_" + str(edges[i].v)} {edges[i].w}\n")