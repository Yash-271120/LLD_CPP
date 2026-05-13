#include <bits/stdc++.h>

using namespace std;

class Node
{
    int key, val;
    Node *prev, *next;

public:
    Node(int key, int val)
    {
        this->key = key;
        this->val = val;

        this->prev = NULL;
        this->next = NULL;
    }

    int getVal()
    {
        return this->val;
    }

    void setVal(int new_val)
    {
        this->val = new_val;
    }

    int getKey()
    {
        return this->key;
    }

    Node *getPrev()
    {
        return this->prev;
    }
    Node *getNext()
    {
        return this->next;
    }

    void setNext(Node *other)
    {
        this->next = other;
    }
    void setPrev(Node *other)
    {
        this->prev = other;
    }
};

class List
{
    int capacity, size;
    Node *head, *tail;

public:
    List(int n)
    {
        this->capacity = n;
        this->size = 0;

        this->head = new Node(-1, -1);
        this->tail = new Node(-1, -1);

        this->head->setNext(tail);
        this->tail->setPrev(head);
    }

    int getSize()
    {
        return this->size;
    }

    void addToFront(Node *node)
    {
        Node *nextNode = this->head->getNext();
        node->setPrev(this->head);
        node->setNext(nextNode);
        nextNode->setPrev(node);
        this->head->setNext(node);
        this->size++;
    }

    Node *removeFromBack()
    {
        Node *lastNode = this->tail->getPrev();
        this->removeNode(lastNode);
        return lastNode;
    }

    void removeNode(Node *node)
    {
        Node *prevNode = node->getPrev();
        Node *nextNode = node->getNext();

        prevNode->setNext(nextNode);
        nextNode->setPrev(prevNode);

        node->setNext(NULL);
        node->setPrev(NULL);
        this->size--;
    }
};

class LRUCache1
{
    int size;
    List *linkedList;
    map<int, Node *> keyToNodeMap;

public:
    LRUCache1(int n)
    {
        this->size = n;
        this->linkedList = new List(n);
    }

    void evict()
    {
        if (this->linkedList->getSize() > this->size)
        {
            Node *nodeRemoved = this->linkedList->removeFromBack();
            this->keyToNodeMap.erase(nodeRemoved->getKey());
        }
    }

    int get(int key)
    {
        // check if key exists;
        if (keyToNodeMap.find(key) == keyToNodeMap.end())
        {
            // return -1; or throw
            return -1;
        }
        else
        {
            Node *node = keyToNodeMap[key];
            int val = node->getVal();
            // move the node to front
            // 1. remvoe from back
            this->linkedList->removeNode(node);
            // 2. add to front
            this->linkedList->addToFront(node);

            return val;
        }
    }

    void set(int key, int new_val)
    {
        // check if key exists
        if (keyToNodeMap.find(key) == keyToNodeMap.end())
        {
            // create a node
            Node *node = new Node(key, new_val);
            // insert the key
            this->keyToNodeMap[key] = node;
            this->linkedList->addToFront(node);
        }
        else
        {
            Node *node = keyToNodeMap[key];
            // move the node to front
            // 1. remvoe from back
            this->linkedList->removeNode(node);
            // 2. add to front
            this->linkedList->addToFront(node);

            node->setVal(new_val);
        }

        this->evict();
    }
};

vector<string> tokenizeInput(string &s)
{
    string token = "";
    vector<string> tokens;
    int idx = 0;
    while (idx < s.size())
    {
        if (s[idx] == ' ')
        {
            tokens.push_back(token);
            token = "";
        }
        else
        {
            token += s[idx];
        }
        idx++;
    }

    if (tokens.size())
    {
        tokens.push_back(token);
    }

    return tokens;
}

int main()
{
    cout << "USAGE:" << endl;
    cout << "PUT key value" << endl;
    cout << "GET key" << endl;
    cout << "Starting the REPL loop....." << endl;

    LRUCache1 cache(2);

    while (true)
    {
        string s;
        getline(cin, s);
        vector<string> tokens = tokenizeInput(s);
        if (tokens.size() == 0)
        {
            cout << "invalid usage1";
            return 0;
        }

        if (tokens[0] == "PUT")
        {
            if (tokens.size() != 3)
            {
                cout << "invalid usage2";
                return 0;
            }
            else
            {
                int key = stoi(tokens[1]);
                int val = stoi(tokens[2]);
                cache.set(key, val);
            }
        }
        else if (tokens[0] == "GET")
        {

            if (tokens.size() != 2)
            {
                cout << "invalid usage3";
                return 0;
            }

            int key = stoi(tokens[1]);
            cout << cache.get(key) << endl;
        }
        else
        {
            cout << "invalid usage";
            return 0;
        }
    }

    return 0;
}