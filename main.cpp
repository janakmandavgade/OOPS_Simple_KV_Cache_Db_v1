#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class CacheItem
{
private:
    string stringValue;
    int timer;

public:
    CacheItem(string value, int timer)
    {
        this->timer = timer;
        this->stringValue = value;
    }

    int checkTimer()
    {
        return timer;
    }

    string getValue()
    {
        return stringValue;
    }
};

class KV_Store
{
private:
    unordered_map<string, CacheItem *> mpp;

public:
    KV_Store() {}

    ~KV_Store()
    {
        for (auto it : mpp)
        {
            delete it.second;
        }
    }

    bool insertItem(string s, CacheItem *c)
    {
        if (mpp.find(s) != mpp.end())
        {
            cout << "Key Already Exists" << endl;
            return false;
        }
        mpp[s] = c;
        cout << "Inserted inside the store" << endl;
        return true;
    }

    CacheItem *getItem(string s, int currTime)
    {
        unordered_map<string, CacheItem *>::iterator it = mpp.find(s);
        if (it == mpp.end())
        {
            cout << "Value not Found" << endl;
            return NULL;
        }
        else
        {
            if (currTime > it->second->checkTimer())
            {
                cout << "Oops Key is Expired" << endl;
                delete it->second;
                mpp.erase(it);
                return NULL;
            }
            else
            {
                cout << "Item Found:" << it->second->getValue() << endl;
                return it->second;
            }
        }

        return NULL;
    }
};

int main()
{
    CacheItem *c1 = new CacheItem("c1", 1);
    CacheItem *c2 = new CacheItem("c1", 2);
    CacheItem *c3 = new CacheItem("c1", 3);
    CacheItem *c4 = new CacheItem("c1", 4);

    KV_Store *store = new KV_Store();

    store->insertItem("s1", c1);
    store->insertItem("s2", c2);
    store->insertItem("s3", c3);
    store->insertItem("s4", c4);
    store->insertItem("s4", c4);

    store->getItem("s1", 1);
    store->getItem("s1", 3);

    delete c1;
    delete c2;
    delete c3;
    delete c4;
    delete store;
}