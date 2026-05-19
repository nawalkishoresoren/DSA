#include<bits/stdc++.h>

using namespace std;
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


class Solution {
public:

    Node* copyRandomList(Node* head) 
    {
        unordered_map<Node*,Node*>umap;
        if(!head) return head;
        
        //old head
        Node* old_head = head;

        //new head
        Node* new_head = new Node(old_head->val);
        umap[old_head] = new_head;
        Node* new_curr = new_head;

        //1st pass to get copy the nodes and enter data into the unordered map.
        while(old_head->next)
        {
            Node* next_node = new Node(old_head->next->val);
            umap[old_head->next] = next_node;
            new_curr->next = next_node;
            new_curr = next_node;
            old_head = old_head->next;
        }


        //2nd pass to get copy the the random pointers.
        new_curr = new_head;
        old_head = head;

        while(old_head)
        {
            new_curr->random = umap[old_head->random];
            new_curr = new_curr->next;
            old_head = old_head->next;
        }

        return new_head;
    }
};