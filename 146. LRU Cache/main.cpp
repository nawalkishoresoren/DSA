#include<bits/stdc++.h>

using namespace std;

class LRUCache {
public:
    class Node{
        public:
        int key,value;
        Node*next;
        Node* prev;

        Node(int k,int v){
            key = k;
            value = v;
            next=prev=nullptr;
        }
    };

    unordered_map<int,Node*>umap;

    Node* head = new Node(-1,-1);
    Node* tail = new Node(-1,-1);

    int limit;

    LRUCache(int capacity) 
    {
        limit = capacity;
        head->next = tail;
        tail->prev = head;
    }
    
    int get(int key) 
    {
        if(umap.find(key)!=umap.end())
        {
            //the key is present
            delete_node(umap[key]);
            add_node(umap[key]);
            return umap[key]->value;
        }
        return -1;
        
    }
    
    void put(int key, int value) 
    {
        if(umap.find(key)!=umap.end())
        {
            //the key is present
            delete_node(umap[key]);
            umap.erase(key);
        }
        if(umap.size()==limit)
        {
            Node* lru = tail->prev;
            delete_node(lru);
            umap.erase(lru->key);
            delete(lru);
        }

        Node* new_node = new Node(key,value);
        add_node(new_node);
        umap[key] = new_node;
        
    }

    void add_node(Node* node)
    {
        Node* old_element = head->next;
        head->next = node;
        node->next = old_element;
        node->prev = head;
        old_element->prev = node;
    }

    void delete_node(Node* node)
    {
        Node* prev_element = node->prev;
        Node* next_elemet = node->next;

        prev_element->next = next_elemet;
        next_elemet->prev = prev_element;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */