//name: hadiya sajid
//cms id: 541114

#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int EMPTY = -1;
const int DELETED = -2;
const int M = 11;

//prints expected and actual result of a test
void check(string test, string expected, string actual) {
    cout << test << " | expected: " << expected << " | actual: " << actual;
    if (expected == actual)
        cout << " | PASS" << endl;
    else
        cout << " | FAIL" << endl;
}

//changes true or false into text
string tf(bool b) {
    if (b)
        return "true";
    return "false";
}

//task 1 separate chaining
vector<vector<int>> table(7);
int chainCount = 0;

//adds key at the end of its bucket
void insertKey(int key) {
    int index = key % table.size();
    table[index].push_back(key);
    chainCount++;
}

//looks only in the bucket of the key
bool searchKey(int key) {
    int index = key % table.size();
    for (int i = 0; i < table[index].size(); i++) {
        if (table[index][i] == key)
            return true;
    }
    return false;
}

//erases the key from its bucket
//erase can shift the later elements of the bucket so it can take O(size of bucket)
bool removeKey(int key) {
    int index = key % table.size();
    for (int i = 0; i < table[index].size(); i++) {
        if (table[index][i] == key) {
            table[index].erase(table[index].begin() + i);
            chainCount--;
            return true;
        }
    }
    return false;
}

//shows all buckets even empty ones
void displayTable() {
    for (int i = 0; i < table.size(); i++) {
        cout << i << ": ";
        for (int j = 0; j < table[i].size(); j++)
            cout << table[i][j] << " ";
        cout << endl;
    }
}

//prints stored keys and load factor
void chainLoad() {
    cout << "keys stored: " << chainCount;
    cout << " load factor: " << (double)chainCount / table.size() << endl;
}

void task1() {
    cout << "--- task 1 separate chaining ---" << endl;
    table = vector<vector<int>>(7);
    chainCount = 0;

    int keys[] = {7, 18, 25, 10, 15, 20};
    for (int i = 0; i < 6; i++)
        insertKey(keys[i]);
    displayTable();

    check("search 25", "true", tf(searchKey(25)));
    check("search 99", "false", tf(searchKey(99)));
    cout << "before deletion ";
    chainLoad();

    check("remove 25", "true", tf(removeKey(25)));
    check("search 25 again", "false", tf(searchKey(25)));
    check("remove 99", "false", tf(removeKey(99)));
    cout << "after deletion ";
    chainLoad();
    displayTable();
}

//open addressing used by task 2, 3 and 4
//type 1 is linear, type 2 is quadratic and type 3 is double hashing

int linearT[M], quadT[M], doubleT[M];

//makes all slots empty
void resetTable(int t[]) {
    for (int i = 0; i < M; i++)
        t[i] = EMPTY;
}

//gives the index for attempt i
int getIndex(int key, int i, int type) {
    int h1 = key % M;
    if (type == 1)
        return (h1 + i) % M;
    if (type == 2)
        return (h1 + i * i) % M;
    int h2 = 7 - (key % 7);
    return (h1 + i * h2) % M;
}

//stores key in first empty or deleted slot
//show is false when we dont want to print the visited slots
bool insertOpen(int t[], int key, int type, bool show = true) {
    if (show)
        cout << "insert " << key << " visited: ";
    for (int i = 0; i < M; i++) {
        int index = getIndex(key, i, type);
        if (show)
            cout << index << " ";
        if (t[index] == EMPTY || t[index] == DELETED) {
            t[index] = key;
            if (show)
                cout << "(probes " << i + 1 << ")" << endl;
            return true;
        }
    }
    if (show)
        cout << "(probes " << M << ") no slot found" << endl;
    return false;
}

//skips deleted slots and stops at empty or after m attempts
int searchOpen(int t[], int key, int type) {
    for (int i = 0; i < M; i++) {
        int index = getIndex(key, i, type);
        if (t[index] == EMPTY)
            return -1;
        if (t[index] == key)
            return index;
    }
    return -1;
}

//finds the key with same search and puts deleted marker
bool removeOpen(int t[], int key, int type) {
    int index = searchOpen(t, key, type);
    if (index == -1)
        return false;
    t[index] = DELETED;
    return true;
}

//shows slots with labels
void displayOpen(int t[]) {
    for (int i = 0; i < M; i++) {
        cout << i << ":";
        if (t[i] == EMPTY)
            cout << "EMPTY ";
        else if (t[i] == DELETED)
            cout << "DELETED ";
        else
            cout << t[i] << " ";
    }
    cout << endl;
}

//deleted slots are not counted as keys
void openLoad(int t[]) {
    int n = 0;
    for (int i = 0; i < M; i++) {
        if (t[i] >= 0)
            n++;
    }
    cout << "keys stored: " << n << " load factor: " << (double)n / M << endl;
}

//fills all slots then tests a full table
void fullTableTest(int t[], int type) {
    cout << "full table test" << endl;
    resetTable(t);
    for (int k = 0; k <= 10; k++)
        insertOpen(t, k, type, false);
    displayOpen(t);
    check("insert 11 in full table", "false", tf(insertOpen(t, 11, type)));
    check("remove 5", "true", tf(removeOpen(t, 5, type)));
    check("insert 11 again", "true", tf(insertOpen(t, 11, type)));
    check("search 11", "5", to_string(searchOpen(t, 11, type)));
    displayOpen(t);

    cout << "empty table test" << endl;
    resetTable(t);
    check("search 5", "-1", to_string(searchOpen(t, 5, type)));
    check("remove 5", "false", tf(removeOpen(t, 5, type)));
}

void task2() {
    cout << "--- task 2 linear probing ---" << endl;
    resetTable(linearT);
    check("insert 10", "true", tf(insertOpen(linearT, 10, 1)));
    check("insert 21", "true", tf(insertOpen(linearT, 21, 1)));
    check("insert 32", "true", tf(insertOpen(linearT, 32, 1)));
    displayOpen(linearT);

    check("remove 21", "true", tf(removeOpen(linearT, 21, 1)));
    check("search 32", "1", to_string(searchOpen(linearT, 32, 1)));
    check("insert 43", "true", tf(insertOpen(linearT, 43, 1)));
    check("43 reuses deleted slot", "0", to_string(searchOpen(linearT, 43, 1)));
    check("search 99", "-1", to_string(searchOpen(linearT, 99, 1)));
    displayOpen(linearT);
    openLoad(linearT);

    fullTableTest(linearT, 1);
}

void task3() {
    cout << "--- task 3 quadratic probing ---" << endl;
    resetTable(quadT);
    int keys[] = {4, 15, 26, 37, 48, 59};
    for (int i = 0; i < 6; i++)
        check("insert " + to_string(keys[i]), "true", tf(insertOpen(quadT, keys[i], 2)));
    check("insert 70", "false", tf(insertOpen(quadT, 70, 2)));
    displayOpen(quadT);
    openLoad(quadT);

    //i*i % 11 only gives 0 1 4 9 5 3 so from 4 it only reaches 4 5 8 2 9 7
    //slots 0 1 3 6 10 are never reached so 70 fails even though the table is not full
    cout << "slots never reached from hash 4: 0 1 3 6 10" << endl;

    check("remove 15", "true", tf(removeOpen(quadT, 15, 2)));
    check("search 59", "7", to_string(searchOpen(quadT, 59, 2)));
    //deleted slot 5 is on the path of 70 so now it can be reused
    check("insert 70 again", "true", tf(insertOpen(quadT, 70, 2)));
    //81 also hashes to 4 and its path repeats but search stops after 11 attempts
    check("search 81 missing", "-1", to_string(searchOpen(quadT, 81, 2)));
    displayOpen(quadT);
}

void task4() {
    cout << "--- task 4 double hashing ---" << endl;
    resetTable(doubleT);
    int keys[] = {4, 15, 26, 37, 48, 59, 70};
    for (int i = 0; i < 7; i++) {
        cout << "key " << keys[i] << " h1: " << keys[i] % 11;
        cout << " h2: " << 7 - (keys[i] % 7) << endl;
        check("insert " + to_string(keys[i]), "true", tf(insertOpen(doubleT, keys[i], 3)));
    }
    displayOpen(doubleT);
    openLoad(doubleT);

    //in task 3 inserting 70 failed after 11 probes but here it took only 2 probes
    //11 is prime so any step from 1 to 7 has no common factor with 11 and visits every slot

    check("search 59", "8", to_string(searchOpen(doubleT, 59, 3)));
    check("search 81 missing", "-1", to_string(searchOpen(doubleT, 81, 3)));
    check("remove 4", "true", tf(removeOpen(doubleT, 4, 3)));
    check("search 4 again", "-1", to_string(searchOpen(doubleT, 4, 3)));
    check("search 15 after delete", "10", to_string(searchOpen(doubleT, 15, 3)));
    check("search 70 after delete", "0", to_string(searchOpen(doubleT, 70, 3)));
    displayOpen(doubleT);

    fullTableTest(doubleT, 3);
}

//review answers
//1 deleted means a key was there before so other keys may be further on the path
//empty means nothing was ever stored there so the key cannot be after it
//2 quadratic probing only visits some slots so it can miss empty slots
//linear probing checks every slot one by one so it finds space if there is any
//3 h2 is the step size so keys with the same h1 still follow different paths
//4 load factor is n/m which shows how full the table is
//a higher load factor means more collisions so search takes more probes
//5 chaining worst case is O(n) where n is the number of keys if all go in one bucket
//open addressing worst case is O(m) where m is the number of slots

int main() {
    int choice;
    do {
        cout << endl << "1. separate chaining" << endl;
        cout << "2. linear probing" << endl;
        cout << "3. quadratic probing" << endl;
        cout << "4. double hashing" << endl;
        cout << "0. exit" << endl;
        cout << "enter choice: ";
        cin >> choice;
        if (!cin) {
            cout << "invalid choice" << endl;
            break;
        }

        if (choice == 1)
            task1();
        else if (choice == 2)
            task2();
        else if (choice == 3)
            task3();
        else if (choice == 4)
            task4();
        else if (choice != 0)
            cout << "invalid choice" << endl;
    } while (choice != 0);

    return 0;
}
