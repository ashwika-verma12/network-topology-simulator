
#include <stdio.h>
#include <string.h>

#define MAX_DEVICES 10
#define INF 999999

struct Device {
    int id;
    char name[30];
    char type[20];
};

struct Device devices[MAX_DEVICES];
int graph[MAX_DEVICES][MAX_DEVICES];
int deviceCount = 0;

// Add a device
void addDevice() {
    if (deviceCount >= MAX_DEVICES) {
        printf("Maximum device limit reached!\n");
        return;
    }

    devices[deviceCount].id = deviceCount + 1;

    printf("Enter device name: ");
    scanf("%29s", devices[deviceCount].name);

    printf("Enter device type: ");
    scanf("%19s", devices[deviceCount].type);

    deviceCount++;

    printf("Device added successfully!\n");
}

// Display devices
void displayDevices() {
    if (deviceCount == 0) {
        printf("No devices available.\n");
        return;
    }

    printf("\n--- Network Devices ---\n");

    for (int i = 0; i < deviceCount; i++) {
        printf("ID: %d | Name: %s | Type: %s\n",
               devices[i].id,
               devices[i].name,
               devices[i].type);
    }
}

// Connect two devices with a weight
void connectDevices() {
    int id1, id2, weight;

    if (deviceCount < 2) {
        printf("Add at least two devices first.\n");
        return;
    }

    displayDevices();

    printf("Enter first device ID: ");
    scanf("%d", &id1);

    printf("Enter second device ID: ");
    scanf("%d", &id2);

    if (id1 < 1 || id1 > deviceCount ||
        id2 < 1 || id2 > deviceCount) {
        printf("Invalid device ID!\n");
        return;
    }

    if (id1 == id2) {
        printf("A device cannot connect to itself!\n");
        return;
    }

    if (graph[id1 - 1][id2 - 1] != 0) {
        printf("Connection already exists!\n");
        return;
    }

    printf("Enter connection weight (cost/distance): ");
    scanf("%d", &weight);

    if (weight <= 0) {
        printf("Weight must be positive!\n");
        return;
    }

    graph[id1 - 1][id2 - 1] = weight;
    graph[id2 - 1][id1 - 1] = weight;

    printf("Devices connected successfully!\n");
}

// Display connections
void displayConnections() {
    int found = 0;

    printf("\n--- Network Connections ---\n");

    for (int i = 0; i < deviceCount; i++) {
        for (int j = i + 1; j < deviceCount; j++) {
            if (graph[i][j] != 0) {
                printf("%s <--> %s | Weight: %d\n",
                       devices[i].name,
                       devices[j].name,
                       graph[i][j]);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No connections available.\n");
    }
}

// BFS traversal
void BFS(int start) {
    int visited[MAX_DEVICES] = {0};
    int queue[MAX_DEVICES];
    int front = 0, rear = 0;

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Traversal: ");

    while (front < rear) {
        int current = queue[front++];

        printf("%s -> ", devices[current].name);

        for (int i = 0; i < deviceCount; i++) {
            if (graph[current][i] != 0 && !visited[i]) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }

    printf("END\n");
}

// DFS helper function
void DFSUtil(int current, int visited[]) {
    visited[current] = 1;

    printf("%s -> ", devices[current].name);

    for (int i = 0; i < deviceCount; i++) {
        if (graph[current][i] != 0 && !visited[i]) {
            DFSUtil(i, visited);
        }
    }
}

// DFS traversal
void DFS(int start) {
    int visited[MAX_DEVICES] = {0};

    printf("\nDFS Traversal: ");
    DFSUtil(start, visited);
    printf("END\n");
}

// Choose starting device
int getStartDevice() {
    int id;

    if (deviceCount == 0) {
        printf("No devices available.\n");
        return -1;
    }

    displayDevices();

    printf("Enter starting device ID: ");
    scanf("%d", &id);

    if (id < 1 || id > deviceCount) {
        printf("Invalid device ID!\n");
        return -1;
    }

    return id - 1;
}

// Dijkstra's shortest path algorithm
void dijkstra() {
    int start, end;
    int distance[MAX_DEVICES];
    int visited[MAX_DEVICES] = {0};
    int parent[MAX_DEVICES];

    if (deviceCount < 2) {
        printf("Add at least two devices first.\n");
        return;
    }

    displayDevices();

    printf("Enter starting device ID: ");
    scanf("%d", &start);

    printf("Enter destination device ID: ");
    scanf("%d", &end);

    if (start < 1 || start > deviceCount ||
        end < 1 || end > deviceCount) {
        printf("Invalid device ID!\n");
        return;
    }

    start--;
    end--;

    for (int i = 0; i < deviceCount; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    distance[start] = 0;

    for (int i = 0; i < deviceCount; i++) {
        int min = INF;
        int current = -1;

        for (int j = 0; j < deviceCount; j++) {
            if (!visited[j] && distance[j] < min) {
                min = distance[j];
                current = j;
            }
        }

        if (current == -1)
            break;

        visited[current] = 1;

        for (int j = 0; j < deviceCount; j++) {
            if (graph[current][j] > 0 &&
                !visited[j] &&
                distance[current] + graph[current][j] < distance[j]) {

                distance[j] = distance[current] + graph[current][j];
                parent[j] = current;
            }
        }
    }

    if (distance[end] == INF) {
        printf("No path exists between these devices.\n");
        return;
    }

    int path[MAX_DEVICES];
    int count = 0;
    int current = end;

    while (current != -1) {
        path[count++] = current;
        current = parent[current];
    }

    printf("\nShortest Path: ");

    for (int i = count - 1; i >= 0; i--) {
        printf("%s", devices[path[i]].name);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Weight: %d\n", distance[end]);
}

// Display adjacency matrix
void displayMatrix() {
    printf("\n--- Adjacency Matrix ---\n");

    printf("    ");

    for (int i = 0; i < deviceCount; i++) {
        printf("%4d", devices[i].id);
    }

    printf("\n");

    for (int i = 0; i < deviceCount; i++) {
        printf("%4d", devices[i].id);

        for (int j = 0; j < deviceCount; j++) {
            printf("%4d", graph[i][j]);
        }

        printf("\n");
    }
}

// Main menu
int main() {
    int choice;
    int start;

    do {
        printf("\n===== NETWORK TOPOLOGY SIMULATOR =====\n");
        printf("1. Add Device\n");
        printf("2. View Devices\n");
        printf("3. Connect Devices\n");
        printf("4. View Connections\n");
        printf("5. BFS Traversal\n");
        printf("6. DFS Traversal\n");
        printf("7. Shortest Path (Dijkstra)\n");
        printf("8. View Adjacency Matrix\n");
        printf("9. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addDevice();
                break;

            case 2:
                displayDevices();
                break;

            case 3:
                connectDevices();
                break;

            case 4:
                displayConnections();
                break;

            case 5:
                start = getStartDevice();
                if (start != -1)
                    BFS(start);
                break;

            case 6:
                start = getStartDevice();
                if (start != -1)
                    DFS(start);
                break;

            case 7:
                dijkstra();
                break;

            case 8:
                displayMatrix();
                break;

            case 9:
                printf("Exiting simulator. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 9);

    return 0;
}
