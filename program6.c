#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define MAX_CITIES 20
#define NAME_LEN 50
 
char cityNames[MAX_CITIES][NAME_LEN];
int adjMatrix[MAX_CITIES][MAX_CITIES];
int numCities = 0;
 
int getCityIndex(const char *name) {
   for (int i = 0; i < numCities; i++) {
       if (strcmp(cityNames[i], name) == 0) {
           return i;
       }
   }
   return -1;
}
 
void createGraph() {
   int roads;
   printf("\nEnter number of cities (N, max %d): ", MAX_CITIES);
   if (scanf("%d", &numCities) != 1 || numCities <= 0 || numCities > MAX_CITIES) {
       printf("Invalid number of cities!\n");
       numCities = 0;
       return;
   }
 
   for (int i = 0; i < numCities; i++) {
       for (int j = 0; j < numCities; j++) {
           adjMatrix[i][j] = 0;
       }
   }
 
   printf("Enter names of %d cities:\n", numCities);
   for (int i = 0; i < numCities; i++) {
       printf("  City %d: ", i + 1);
       scanf(" %[^\n]", cityNames[i]);
   }
 
   printf("\nEnter total number of bidirectional roads: ");
   scanf("%d", &roads);
 
   for (int i = 0; i < roads; i++) {
       char src[NAME_LEN], dest[NAME_LEN];
       printf("  Road %d (format: CityA CityB): ", i + 1);
       scanf(" %s %s", src, dest);
 
       int u = getCityIndex(src);
       int v = getCityIndex(dest);
 
       if (u != -1 && v != -1) {
           adjMatrix[u][v] = 1;
           adjMatrix[v][u] = 1;
       } else {
           printf("  Error: City '%s' or '%s' not found. Skipping road.\n", src, dest);
       }
   }
 
   printf("Graph created successfully.\n");
}
 
void displayGraph() {
   if (numCities == 0) {
       printf("\nGraph is empty! Create the graph first.\n");
       return;
   }
 
   printf("\n--- GRAPH (ADJACENCY MATRIX) ---\n");
   printf("%-15s", "");
   for (int i = 0; i < numCities; i++) {
       printf("%-15s", cityNames[i]);
   }
   printf("\n");
 
   for (int i = 0; i < numCities; i++) {
       printf("%-15s", cityNames[i]);
       for (int j = 0; j < numCities; j++) {
           printf("%-15d", adjMatrix[i][j]);
       }
       printf("\n");
   }
}
 
void dfs(int current, int visited[]) {
   visited[current] = 1;
   for (int i = 0; i < numCities; i++) {
       if (adjMatrix[current][i] == 1 && !visited[i]) {
           dfs(i, visited);
       }
   }
}
 
void printReachableCities() {
   if (numCities == 0) {
       printf("\nGraph is empty!\n");
       return;
   }
 
   char startCity[NAME_LEN];
   printf("\nEnter starting city: ");
   scanf(" %[^\n]", startCity);
 
   int startIdx = getCityIndex(startCity);
   if (startIdx == -1) {
       printf("City '%s' not found in graph.\n", startCity);
       return;
   }
 
   int visited[MAX_CITIES] = {0};
   dfs(startIdx, visited);
 
   printf("\nCities reachable from '%s':\n", startCity);
   int count = 0;
   for (int i = 0; i < numCities; i++) {
       if (i != startIdx && visited[i]) {
           printf("  - %s\n", cityNames[i]);
           count++;
       }
   }
 
   if (count == 0) {
       printf("  No other cities are reachable from %s.\n", startCity);
   }
}
 
void checkConnection() {
   if (numCities == 0) {
       printf("\nGraph is empty!\n");
       return;
   }
 
   char cityA[NAME_LEN], cityB[NAME_LEN];
   printf("\nEnter First City: ");
   scanf(" %[^\n]", cityA);
   printf("Enter Second City: ");
   scanf(" %[^\n]", cityB);
 
   int u = getCityIndex(cityA);
   int v = getCityIndex(cityB);
 
   if (u == -1 || v == -1) {
       printf("One or both cities not found in graph.\n");
       return;
   }
 
   int visited[MAX_CITIES] = {0};
   dfs(u, visited);
 
   if (visited[v]) {
       printf("\nResult: YES, '%s' and '%s' are connected via road.\n", cityA, cityB);
   } else {
       printf("\nResult: NO, '%s' and '%s' are NOT connected via road.\n", cityA, cityB);
   }
}
 
int main() {
   int choice;
 
   while (1) {
       printf("\n========= CITY CONNECTIVITY GRAPH MENU =========\n");
       printf("1. Create City Road Graph\n");
       printf("2. Display Graph (Adjacency Matrix)\n");
       printf("3. Print Reachable Cities from a Given City\n");
       printf("4. Check if Two Cities are Connected\n");
       printf("5. Exit\n");
       printf("Enter your choice (1-5): ");
 
       if (scanf("%d", &choice) != 1) {
           printf("Invalid input! Exiting.\n");
           break;
       }
 
       switch (choice) {
           case 1:
               createGraph();
               break;
           case 2:
               displayGraph();
               break;
           case 3:
               printReachableCities();
               break;
           case 4:
               checkConnection();
               break;
           case 5:
               printf("Exiting system. Goodbye!\n");
               return 0;
           default:
               printf("Invalid option! Select between 1 and 5.\n");
       }
   }
 
   return 0;
}
