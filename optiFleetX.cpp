#include <bits/stdc++.h>
using namespace std;

class Delivery {
public:
    int id;
    int urgency;
    int location;
    int heapIndex;

    Delivery(int i, int u, int loc) : id(i), urgency(u), location(loc), heapIndex(-1) {}

    bool operator<(const Delivery &other) const {
        // Higher urgency first, if tie, smaller ID first
        if (urgency == other.urgency) return id < other.id;
        return urgency > other.urgency;
    }
};

class Vehicle {
public:
    int id;
    int currentLocation;
    vector<int> assignedDeliveries;

    Vehicle(int i, int loc) : id(i), currentLocation(loc) {}
};

class Graph {
    int V;
    vector<vector<pair<int,int>>> adj;
public:
    Graph(int nodes) : V(nodes), adj(nodes) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

    vector<int> dijkstra(int start) {
        vector<int> dist(V, INT_MAX);
        dist[start] = 0;
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        pq.push({0, start});

        while(!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if(d > dist[u]) continue;
            for(auto [v,w]: adj[u]) {
                if(dist[v] > dist[u] + w) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    }
};

class MinHeap {
    vector<Delivery*> heap;

    void heapUp(int i) {
        while(i > 0 && *heap[i] < *heap[(i-1)/2]) {
            swap(heap[i], heap[(i-1)/2]);
            heap[i]->heapIndex = i;
            heap[(i-1)/2]->heapIndex = (i-1)/2;
            i = (i-1)/2;
        }
    }

    void heapDown(int i) {
        int n = heap.size();
        while(2*i + 1 < n) {
            int left = 2*i + 1;
            int right = left + 1;
            int smallest = i;

            if(left < n && *heap[left] < *heap[smallest]) smallest = left;
            if(right < n && *heap[right] < *heap[smallest]) smallest = right;

            if(smallest == i) break;
            swap(heap[i], heap[smallest]);
            heap[i]->heapIndex = i;
            heap[smallest]->heapIndex = smallest;
            i = smallest;
        }
    }

public:
    void insert(Delivery* d) {
        d->heapIndex = heap.size();
        heap.push_back(d);
        heapUp(d->heapIndex);
    }

    Delivery* pop() {
        if(heap.empty()) return nullptr;
        Delivery* top = heap[0];
        heap[0] = heap.back();
        heap[0]->heapIndex = 0;
        heap.pop_back();
        heapDown(0);
        return top;
    }

    void update(Delivery* d) {
        heapDown(d->heapIndex);
        heapUp(d->heapIndex);
    }

    void remove(Delivery* d) {
        int i = d->heapIndex;
        heap[i] = heap.back();
        heap[i]->heapIndex = i;
        heap.pop_back();
        heapDown(i);
        heapUp(i);
    }

    bool empty() { return heap.empty(); }
};

class OptiFleetXManager {
    map<int, Delivery*> deliveries;
    map<int, Vehicle*> vehicles;
    MinHeap deliveryHeap;
    Graph cityMap;

public:
    OptiFleetXManager(int nodes) : cityMap(nodes) {}

    void addVehicle(int id, int location) {
        vehicles[id] = new Vehicle(id, location);
    }

    void addDelivery(int id, int urgency, int location) {
        Delivery* d = new Delivery(id, urgency, location);
        deliveries[id] = d;
        deliveryHeap.insert(d);
        cout << "Delivery " << id << " added to OptiFleetX system.\n";
    }

    void cancelDelivery(int id) {
        if(deliveries.find(id) != deliveries.end()) {
            deliveryHeap.remove(deliveries[id]);
            delete deliveries[id];
            deliveries.erase(id);
            cout << "Delivery " << id << " canceled.\n";
        } else {
            cout << "Delivery " << id << " not found.\n";
        }
    }

    void updateDelivery(int id, int urgency) {
        if(deliveries.find(id) != deliveries.end()) {
            deliveries[id]->urgency = urgency;
            deliveryHeap.update(deliveries[id]);
            cout << "Delivery " << id << " urgency updated to " << urgency << ".\n";
        } else {
            cout << "Delivery " << id << " not found.\n";
        }
    }

    void assignVehicle(int vid) {
        if(vehicles.find(vid) == vehicles.end()) {
            cout << "Vehicle " << vid << " not found.\n";
            return;
        }
        if(deliveryHeap.empty()) {
            cout << "No deliveries available for assignment.\n";
            return;
        }
        Vehicle* v = vehicles[vid];
        Delivery* d = deliveryHeap.pop();
        v->assignedDeliveries.push_back(d->id);
        v->currentLocation = d->location;
        deliveries.erase(d->id);
        delete d;
        cout << "Vehicle " << vid << " assigned a delivery in OptiFleetX.\n";
    }

    void getNextDelivery() {
        if(deliveryHeap.empty()) {
            cout << "No pending deliveries.\n";
            return;
        }
        Delivery* d = deliveryHeap.pop();
        cout << "Next Delivery ID: " << d->id << " at location " << d->location << "\n";
        deliveries.erase(d->id);
        delete d;
    }

    Graph& getCityMap() { return cityMap; }
};

int main(int argc, char** argv) {
    if (argc < 2) {
        cout << "Please provide input file name as an argument.\n";
        return 1;
    }

    ifstream inFile(argv[1]);
    if (!inFile.is_open()) {
        cout << "Failed to open input file.\n";
        return 1;
    }

    ofstream outFile("OptiFleetX_output.txt");
    OptiFleetXManager manager(10); 
    string line;
    while (getline(inFile, line)) {
        stringstream ss(line);
        string cmd;
        ss >> cmd;

        if (cmd == "AddVehicle") {
            int id, loc;
            char ignore;
            ss >> ignore >> id >> ignore >> loc >> ignore; 
            manager.addVehicle(id, loc);
        }
        else if (cmd == "AddDelivery") {
            int id, urgency, dist;
            char ignore;
            ss >> ignore >> id >> ignore >> urgency >> ignore >> dist >> ignore;
            manager.addDelivery(id, urgency, dist);
        }
        else if (cmd == "CancelDelivery") {
            int id;
            char ignore;
            ss >> ignore >> id >> ignore;
            manager.cancelDelivery(id);
        }
        else if (cmd == "UpdateDelivery") {
            int id, urgency;
            char ignore;
            ss >> ignore >> id >> ignore >> urgency >> ignore;
            manager.updateDelivery(id, urgency);
        }
        else if (cmd == "AssignVehicle") {
            int vid;
            char ignore;
            ss >> ignore >> vid >> ignore;
            manager.assignVehicle(vid);
        }
        else if (cmd == "GetNextDelivery") {
            manager.getNextDelivery();
        }
    }

    inFile.close();
    outFile.close();
    return 0;
}
