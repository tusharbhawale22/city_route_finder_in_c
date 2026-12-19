#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_CITIES 7
#define NAME_LEN 32
#define INPUT_BUF_LEN 64
#define NO_EDGE 0

/* Represents the road network of cities using an adjacency matrix. */
typedef struct {
    int cityCount;
    char names[MAX_CITIES][NAME_LEN];
    int distances[MAX_CITIES][MAX_CITIES]; /* 0 means no direct road */
} CityMap;

/* Holds the shortest path result computed by Dijkstra's algorithm. */
typedef struct {
    int totalDistance;
    int path[MAX_CITIES];
    int pathLength;
    int routeFound;
} RouteResult;

/* Initializes the hardcoded map of 7 cities and distances (in km). */
void initCityMap(CityMap *map) {
    const char *cityNames[MAX_CITIES] = {
        "Pune",
        "Mumbai",
        "Nashik",
        "Surat",
        "Vadodara",
        "Ahmedabad",
        "Port Blair" /* Disconnected island city to demonstrate unreachable case */
    };

    map->cityCount = MAX_CITIES;

    /* Copy city names and clear the adjacency matrix. */
    for (int i = 0; i < map->cityCount; i++) {
        strncpy(map->names[i], cityNames[i], NAME_LEN - 1);
        map->names[i][NAME_LEN - 1] = '\0';
        for (int j = 0; j < map->cityCount; j++) {
            map->distances[i][j] = NO_EDGE;
        }
    }

    /* Undirected road distances (in km) between connected cities. */
    map->distances[0][1] = map->distances[1][0] = 150; /* Pune <-> Mumbai */
    map->distances[0][2] = map->distances[2][0] = 210; /* Pune <-> Nashik */
    map->distances[1][2] = map->distances[2][1] = 170; /* Mumbai <-> Nashik */
    map->distances[1][3] = map->distances[3][1] = 270; /* Mumbai <-> Surat */
    map->distances[2][3] = map->distances[3][2] = 240; /* Nashik <-> Surat */
    map->distances[3][4] = map->distances[4][3] = 150; /* Surat <-> Vadodara */
    map->distances[3][5] = map->distances[5][3] = 265; /* Surat <-> Ahmedabad */
    map->distances[4][5] = map->distances[5][4] = 110; /* Vadodara <-> Ahmedabad */
}

/* Prints all cities as a numbered list (1-based for user friendliness). */
void showCities(const CityMap *map) {
    printf("\nAvailable Cities:\n");
    for (int i = 0; i < map->cityCount; i++) {
        printf("  %d. %s\n", i + 1, map->names[i]);
    }
}

/* Safely reads an integer from standard input; returns 1 on success, 0 on invalid input. */
int readInt(const char *prompt, int *outValue) {
    char buffer[INPUT_BUF_LEN];
    char extra = '\0';

    printf("%s", prompt);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }

    /* Discard remaining characters on the line if input exceeded the buffer. */
    if (strchr(buffer, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    /* Succeed only when a single integer (and no trailing non-whitespace text) is entered. */
    if (sscanf(buffer, "%d %c", outValue, &extra) != 1) {
        return 0;
    }
    return 1;
}

/* Prompts the user to pick a valid city number and returns its 0-based index (or -1 if invalid). */
int promptCityIndex(const CityMap *map, const char *prompt) {
    int choice = 0;
    if (!readInt(prompt, &choice)) {
        printf("Invalid input. Please enter a number.\n");
        return -1;
    }
    if (choice < 1 || choice > map->cityCount) {
        printf("Invalid city number. Please choose between 1 and %d.\n", map->cityCount);
        return -1;
    }
    return choice - 1;
}

/* Returns the unvisited city index with the smallest known distance, or -1 if none reachable. */
int findClosestUnvisited(const int dist[], const int visited[], int cityCount) {
    int minDist = INT_MAX;
    int minIndex = -1;

    for (int i = 0; i < cityCount; i++) {
        if (!visited[i] && dist[i] < minDist) {
            minDist = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

/* Reconstructs the path from source to destination using the parent array. */
void buildPath(const int parent[], int dest, RouteResult *result) {
    int reversed[MAX_CITIES];
    int count = 0;
    int current = dest;

    while (current != -1) {
        reversed[count++] = current;
        current = parent[current];
    }

    /* Reverse the collected indices so the path runs from source to destination. */
    result->pathLength = count;
    for (int i = 0; i < count; i++) {
        result->path[i] = reversed[count - 1 - i];
    }
}

/* Runs Dijkstra's algorithm to find the shortest route from source to dest. */
RouteResult findShortestRoute(const CityMap *map, int source, int dest) {
    int dist[MAX_CITIES];
    int visited[MAX_CITIES];
    int parent[MAX_CITIES];
    RouteResult result;

    result.totalDistance = 0;
    result.pathLength = 0;
    result.routeFound = 0;

    /* Initialize distances to infinity, visited flags to 0, and parents to -1. */
    for (int i = 0; i < map->cityCount; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[source] = 0;

    /* Repeatedly pick the closest unvisited city and relax its outgoing edges. */
    for (int step = 0; step < map->cityCount; step++) {
        int u = findClosestUnvisited(dist, visited, map->cityCount);
        if (u == -1 || u == dest) {
            break;
        }
        visited[u] = 1;

        for (int v = 0; v < map->cityCount; v++) {
            int edgeWeight = map->distances[u][v];
            if (!visited[v] && edgeWeight > 0 && dist[u] != INT_MAX) {
                int newDist = dist[u] + edgeWeight;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                }
            }
        }
    }

    if (dist[dest] == INT_MAX) {
        return result; /* No route exists */
    }

    result.routeFound = 1;
    result.totalDistance = dist[dest];
    buildPath(parent, dest, &result);
    return result;
}

/* Prints the computed shortest route or an unreachable message. */
void printRouteResult(const CityMap *map, const RouteResult *result, int source, int dest) {
    if (!result->routeFound) {
        printf("\nNo route exists between %s and %s.\n",
               map->names[source], map->names[dest]);
        return;
    }

    printf("\nShortest Route: ");
    for (int i = 0; i < result->pathLength; i++) {
        printf("%s", map->names[result->path[i]]);
        if (i < result->pathLength - 1) {
            printf(" -> ");
        }
    }
    printf(", Total: %d km\n", result->totalDistance);
}

/* Handles the user interaction for selecting cities and displaying the shortest route. */
void handleFindRoute(const CityMap *map) {
    showCities(map);

    int source = promptCityIndex(map, "\nSelect source city number: ");
    if (source == -1) {
        return;
    }

    int dest = promptCityIndex(map, "Select destination city number: ");
    if (dest == -1) {
        return;
    }

    RouteResult result = findShortestRoute(map, source, dest);
    printRouteResult(map, &result, source, dest);
}

/* Displays the main console menu options. */
void printMenu(void) {
    printf("\n=== City Route Finder ===\n");
    printf("1. Show all cities\n");
    printf("2. Find shortest route\n");
    printf("3. Exit\n");
}

/* Entry point: runs the console menu loop until the user chooses to exit. */
int main(void) {
    CityMap map;
    initCityMap(&map);

    while (1) {
        int choice = 0;
        printMenu();

        if (!readInt("Enter your choice (1-3): ", &choice)) {
            if (feof(stdin)) {
                printf("\nExiting.\n");
                break;
            }
            printf("Invalid input. Please enter 1, 2, or 3.\n");
            continue;
        }

        if (choice == 1) {
            showCities(&map);
        } else if (choice == 2) {
            handleFindRoute(&map);
        } else if (choice == 3) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid option. Please choose 1, 2, or 3.\n");
        }
    }

    return 0;
}
