/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    // Approach 1: Time: O(n) | Space: O(n)
    Node* copyRandomList(Node* head) {
        if(!head) return head;
        unordered_map<Node*, Node*> nodeMap;
        Node* temp = head;
        while(temp){
            nodeMap[temp] = new Node(temp->val);
            temp = temp->next;
        }
        temp = head;
        while(temp){
            // Why can we remove the null checks?: When temp->next or temp->random is nullptr, 
            // unordered_map::operator[] inserts the missing key with a value-initialized mapped value, 
            // which is nullptr for Node*
            nodeMap[temp]->next = nodeMap[temp->next];
            nodeMap[temp]->random = nodeMap[temp->random];
            temp = temp->next;
        }
        return nodeMap[head];
    }
};

// Approach 2: Time: O(n) | Auxiliary Space: O(1) --- too much hassle though
class Solution {
    public:
        
        Node* copyRandomList(Node* head) {
            if (!head) return nullptr;
    
            Node* curr = head;
    
            // 1. Interleave original and copied nodes
            while (curr) {
                Node* copy = new Node(curr->val);
                copy->next = curr->next;
                curr->next = copy;
                curr = copy->next;
            }
    
            // 2. Assign random pointers
            curr = head;
    
            while (curr) {
                curr->next->random = curr->random
                                   ? curr->random->next
                                   : nullptr;
    
                curr = curr->next->next;
            }
    
            // 3. Separate the two lists
            Node* newHead = head->next;
            curr = head;
    
            while (curr) {
                Node* copy = curr->next;
    
                curr->next = copy->next;
                copy->next = copy->next
                           ? copy->next->next
                           : nullptr;
    
                curr = curr->next;
            }
    
            return newHead;
        }
    };