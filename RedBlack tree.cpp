#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;

enum Color { RED, BLACK };

struct Node {
    int key;
    Color color;
    Node *left, *right, *parent;
    Node(int k = 0, Color c = BLACK, Node* l = nullptr, Node* r = nullptr, Node* p = nullptr)
        : key(k), color(c), left(l), right(r), parent(p) {}
};

class RBTree {
private:
    Node* nil;   // sentinel
    Node* root;

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nil) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != nil) x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nil) root = x;
        else if (y == y->parent->right) y->parent->right = x;
        else y->parent->left = x;
        x->right = y;
        y->parent = x;
    }

    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        leftRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
            if (z == root) break;
        }
        root->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == nil) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    Node* treeMinimum(Node* x) {
        while (x->left != nil) x = x->left;
        return x;
    }

    void deleteFixup(Node* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                Node* w = x->parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                Node* w = x->parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    // utility recursive inorder
    void inorderRec(Node* x) const {
        if (x == nil) return;
        inorderRec(x->left);
        cout << x->key << (x->color==RED ? "R " : "B ");
        inorderRec(x->right);
    }

public:
    RBTree() {
        nil = new Node(0, BLACK);
        nil->left = nil->right = nil->parent = nil;
        root = nil;
    }

    ~RBTree() {
        // free nodes with postorder traversal
        if (root != nil) {
            stack<Node*> st;
            st.push(root);
            while (!st.empty()) {
                Node* cur = st.top(); st.pop();
                if (cur->left != nil) st.push(cur->left);
                if (cur->right != nil) st.push(cur->right);
                delete cur;
            }
        }
        delete nil;
    }

    void insert(int key) {
        Node* z = new Node(key, RED, nil, nil, nil);
        Node* y = nil;
        Node* x = root;
        while (x != nil) {
            y = x;
            if (z->key < x->key) x = x->left;
            else if (z->key > x->key) x = x->right;
            else { // clé déjà présente : on ignore l'insertion
                delete z;
                return;
            }
        }
        z->parent = y;
        if (y == nil) root = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;
        z->left = nil;
        z->right = nil;
        z->color = RED;
        insertFixup(z);
    }

    bool search(int key) const {
        Node* x = root;
        while (x != nil) {
            if (key == x->key) return true;
            if (key < x->key) x = x->left;
            else x = x->right;
        }
        return false;
    }

    bool remove(int key) {
        Node* z = root;
        while (z != nil && z->key != key) {
            if (key < z->key) z = z->left;
            else z = z->right;
        }
        if (z == nil) return false; // pas trouvé

        Node* y = z;
        Color y_original_color = y->color;
        Node* x;

        if (z->left == nil) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nil) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = treeMinimum(z->right);
            y_original_color = y->color;
            x = y->right;
            if (y->parent == z) x->parent = y;
            else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (y_original_color == BLACK) deleteFixup(x);
        return true;
    }

    void inorderPrint() const {
        cout << "\nParcours infixe (valeur couleur):\n";
        inorderRec(root);
        cout << endl;
    }

    void BFSprint() const {
        if (root == nil) return;
        cout << "\nParcours largeur (BFS) (val couleur):\n";
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            cout << "(" << cur->key << (cur->color==RED ? "R":"B") << ") ";
            if (cur->left != nil) q.push(cur->left);
            if (cur->right != nil) q.push(cur->right);
        }
        cout << endl;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> vals;
    vals.reserve(1000000);

    ifstream fin("data.txt");
    if (!fin) {
        cerr << "Erreur : impossible d'ouvrir le fichier donnees.txt\n";
        return 1;
    }
    int x;
    while (fin >> x) vals.push_back(x);
    fin.close();

    cout << "Nombres lus : " << vals.size() << "\n";

    RBTree tree;

    // temps insertion
    auto tstart = high_resolution_clock::now();
    for (int v : vals) tree.insert(v);
    auto tend = high_resolution_clock::now();
    auto dureeInsert = duration_cast<milliseconds>(tend - tstart).count();

    cout << "Temps total insertion : " << dureeInsert << " ms\n";

    // recherche de 1
    int target = 13943;
    auto ts1 = high_resolution_clock::now();
    bool found = tree.search(target);
    auto te1 = high_resolution_clock::now();
    auto dureeSearch = duration_cast<nanoseconds>(te1 - ts1).count();
    cout << "Recherche de " << target << " : " << (found ? "TROUVÉ" : "NON TROUVÉ")
         << " (temps " << dureeSearch << " ns)\n";

    // si trouvé, suppression
    if (found) {
        auto ts2 = high_resolution_clock::now();
        bool rem = tree.remove(target);
        auto te2 = high_resolution_clock::now();
        auto dureeDelete = duration_cast<nanoseconds>(te2 - ts2).count();
        cout << "Suppression de " << target << " : " << (rem ? "OK" : "ÉCHEC")
             << " (temps " << dureeDelete << " ns)\n";
    }

    // affichages
    tree.inorderPrint();
    tree.BFSprint();

    return 0;
}
