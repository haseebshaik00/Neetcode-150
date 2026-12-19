// Pattern: HashMap + Binary Search (Floor Search).

// HashMap provides O(1) average-case key lookup.
// Vector insertion is amortized O(1).

// Timestamps are strictly increasing, so no sorting is needed.

// Find the largest stored timestamp <= requested timestamp.

// When mid is eligible, record the answer and search right
// for a potentially larger eligible timestamp.

// Use a reference to avoid copying the vector.

// Time: set() -> O(1) average, amortized.
// Time: get() -> O(log n) average.
// Auxiliary Space: O(1) excluding resizing allocations.
// Overall Storage: O(N).

class TimeMap {
    public:
        unordered_map<string, vector<pair<int, string>>> store;
        TimeMap() {}
        
        void set(string key, string value, int timestamp) {
            store[key].emplace_back(timestamp, value);
        }
        
        string get(string key, int timestamp) {
            if(store.find(key) == store.end()) return "";
            //vector<pair<int, string>> &storeKey = store[key];
            const auto &storeKey = store[key];
            int i = 0, j=storeKey.size()-1;
            string ans = "";
            while(i <= j){
                int mid = i + (j-i)/2;
                if(storeKey[mid].first <= timestamp){
                    ans = storeKey[mid].second;
                    i = mid+1;
                }
                else j=mid-1;
            }
            return ans;
        }
    };
    
    /**
     * Your TimeMap object will be instantiated and called as such:
     * TimeMap* obj = new TimeMap();
     * obj->set(key,value,timestamp);
     * string param_2 = obj->get(key,timestamp);
     */