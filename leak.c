#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================
   STRUCTURE ARBRE METIER (distribution eau)
   ========================================================= */

typedef struct Node {
    char *id;
    double leak_percent;
    struct Node **children;
    int child_count;
} Node;

/* =========================================================
   STRUCTURE AVL (indexation des noeuds)
   ========================================================= */

typedef struct AVL {
    char *key;
    Node *node;
    int height;
    struct AVL *left;
    struct AVL *right;
} AVL;

/* ================= OUTILS AVL ================= */

int max(int a, int b) { return a > b ? a : b; }

int height(AVL *n) { return n ? n->height : 0; }

AVL *rotate_right(AVL *y) {
    AVL *x = y->left;
    AVL *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

AVL *rotate_left(AVL *x) {
    AVL *y = x->right;
    AVL *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

int balance(AVL *n) {
    return n ? height(n->left) - height(n->right) : 0;
}

AVL *avl_insert(AVL *root, const char *key, Node *node) {
    if (!root) {
        AVL *n = malloc(sizeof(AVL));
        n->key = strdup(key);
        n->node = node;
        n->left = n->right = NULL;
        n->height = 1;
        return n;
    }

    int cmp = strcmp(key, root->key);

    if (cmp < 0)
        root->left = avl_insert(root->left, key, node);
    else if (cmp > 0)
        root->right = avl_insert(root->right, key, node);
    else
        return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int b = balance(root);

    if (b > 1 && strcmp(key, root->left->key) < 0)
        return rotate_right(root);

    if (b < -1 && strcmp(key, root->right->key) > 0)
        return rotate_left(root);

    if (b > 1 && strcmp(key, root->left->key) > 0) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }

    if (b < -1 && strcmp(key, root->right->key) < 0) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }

    return root;
}

Node *avl_find(AVL *root, const char *key) {
    if (!root) return NULL;
    int cmp = strcmp(key, root->key);
    if (cmp == 0) return root->node;
    if (cmp < 0) return avl_find(root->left, key);
    return avl_find(root->right, key);
}

void avl_free(AVL *root) {
    if (!root) return;
    avl_free(root->left);
    avl_free(root->right);
    free(root->key);
    free(root);
}

/* =========================================================
   ARBRE METIER
   ========================================================= */

Node *create_node(const char *id, double leak) {
    Node *n = malloc(sizeof(Node));
    n->id = strdup(id);
    n->leak_percent = leak;
    n->children = NULL;
    n->child_count = 0;
    return n;
}

void add_child(Node *parent, Node *child) {
    parent->children = realloc(
        parent->children,
        sizeof(Node *) * (parent->child_count + 1)
    );
    parent->children[parent->child_count++] = child;
}

double compute_leaks(Node *node, double volume) {
    double leak = volume * node->leak_percent / 100.0;
    double remaining = volume - leak;
    double sum = leak;

    if (node->child_count == 0)
        return sum;

    double share = remaining / node->child_count;

    for (int i = 0; i < node->child_count; i++)
        sum += compute_leaks(node->children[i], share);

    return sum;
}

void free_tree(Node *node) {
    for (int i = 0; i < node->child_count; i++)
        free_tree(node->children[i]);
    free(node->children);
    free(node->id);
    free(node);
}

/* =========================================================
   MAIN
   ========================================================= */

int main(int argc, char **argv) {
    if (argc != 2)
        return 1;

    FILE *fsrc = fopen("sources_usine_leaks.dat", "r");
    FILE *fjonc = fopen("jonctions_leak.dat", "r");
    if (!fsrc || !fjonc)
        return 2;

    /* ---- volume entrant total (k.m3) ---- */
    double volume_total = 0.0;
    double v, p;

    while (fscanf(fsrc, "%lf;%lf\n", &v, &p) == 2)
        volume_total += v * (1.0 - p / 100.0);

    fclose(fsrc);

    /* ---- construction arbre + AVL ---- */
    AVL *index = NULL;
    Node *root = NULL;

    char parent[256], child[256];
    double leak;

    while (fscanf(fjonc, "%255[^;];%255[^;];%lf\n",
                  parent, child, &leak) == 3) {

        Node *pnode = avl_find(index, parent);
        if (!pnode) {
            pnode = create_node(parent, 0.0);
            index = avl_insert(index, parent, pnode);
            if (!root) root = pnode;
        }

        Node *cnode = create_node(child, leak);
        index = avl_insert(index, child, cnode);
        add_child(pnode, cnode);
    }

    fclose(fjonc);

    if (!root)
        return 3;

    double total_leak = compute_leaks(root, volume_total);

    printf("%s;%.3f\n", argv[1], total_leak);

    free_tree(root);
    avl_free(index);

    return 0;
}
