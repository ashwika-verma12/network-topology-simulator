# Network Topology Simulator

A simple network topology simulator built using C.

I made this project to understand how computer networks can be represented using graphs and how different graph algorithms work.

## What it does

- Add network devices such as routers, computers and servers.
- Connect devices and assign weights to connections.
- View all devices and their connections.
- Display the network as an adjacency matrix.
- Run BFS and DFS to traverse the network.
- Find the shortest path between two devices using Dijkstra's algorithm.

## Built With

- C
- Structures and arrays
- Graphs and adjacency matrices
- BFS, DFS and Dijkstra's algorithm

## Running the Project

Compile the program:

```bash
clang -Wall -Wextra -std=c11 src/main.c -o simulator
```

Run it:

```bash
./simulator
```

## Example

Consider a network with three devices:

- Router connected to PC1 with weight 5
- Router connected to PC2 with weight 10
- PC1 connected to PC2 with weight 2

The shortest path from Router to PC2 is:

`Router → PC1 → PC2`

Total weight: `7`

## About

This is a personal project I built as part of my learning in Computer Science and Engineering. It helped me get more comfortable with C programming, graph representation and basic graph algorithms.

Total weight: `7`

## About

This is a personal project I built as part of my learning in Computer Science and Engineering. It helped me get more comfortable with C programming, graph representation and basic graph algorithms.
