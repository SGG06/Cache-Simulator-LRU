#include <iostream>
#include <unordered_map>
using namespace std;

class Node {
public:
    int key;
    int value;
    Node* prev;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        prev = next = nullptr;
    }
};

class LRUCache {
private:
    int capacity;

    unordered_map<int, Node*> cache;

    Node* head;
    Node* tail;

    void addNode(Node* node) {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

    void deleteNode(Node* node) {
        Node* prevNode = node->prev;
        Node* nextNode = node->next;

        prevNode->next = nextNode;
        nextNode->prev = prevNode;
    }

public:
    LRUCache(int cap) {
        capacity = cap;

        head = new Node(-1, -1);
        tail = new Node(-1, -1);

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {

        if (cache.find(key) == cache.end())
            return -1;

        Node* node = cache[key];

        deleteNode(node);
        addNode(node);

        return node->value;
    }

    void put(int key, int value) {

        if (cache.find(key) != cache.end()) {

            Node* existing = cache[key];

            deleteNode(existing);
            cache.erase(key);
        }

        if (cache.size() == capacity) {

            Node* lru = tail->prev;

            deleteNode(lru);
            cache.erase(lru->key);

            delete lru;
        }

        Node* newNode = new Node(key, value);

        addNode(newNode);

        cache[key] = newNode;
    }

    void display() {

        Node* temp = head->next;

        cout << "Cache State: ";

        while (temp != tail) {
            cout << "(" << temp->key
                 << "," << temp->value << ") ";
            temp = temp->next;
        }

        cout << endl;
    }
};

int main() {

    LRUCache cache(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);

    cache.display();

    cache.get(2);

    cache.display();

    cache.put(4, 40);

    cache.display();

    return 0;
}