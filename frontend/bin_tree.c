#include "bin_tree.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "log.h"
#include "config.h"
// #include "graphviz.h"

Node *make_new_node(enum NodeDataType type, int data, Node *left, Node *right)
{
    Node *new_node = (Node *)calloc(1, sizeof(Node));
    if (!new_node)
    {
        FLOG("Error while allocating memory for node with value %d", data);
        return NULL;
    }

    new_node->type = type;
    new_node->data = data;
    new_node->left = left;
    new_node->right = right;

    return new_node;
}

// глубокое копирование узла (т.е. также копируем все его подузлы)
Node *copy_node(Node *node)
{
    if (!node)
        return NULL;

    return make_new_node(node->type, node->data, copy_node(node->left), copy_node(node->right));
}

size_t count_tree_size(BinTree *tree)
{
    assert(tree);

    return count_nodes(tree->root);
}

size_t count_nodes(Node *node)
{
    if (!node)
        return 0;
    return count_nodes(node->left) + count_nodes(node->right) + 1;
}

void tree_destroy(BinTree *tree)
{
    assert(tree);

    if (tree->root)
        node_destroy(&tree->root);

    tree->n_nodes = 0;
}

void node_destroy(Node **node)
{
    assert(node);
    assert(*node);

    if ((*node)->left)
        node_destroy(&(*node)->left);

    if ((*node)->right)
        node_destroy(&(*node)->right);

    free_ptr(*node);
}

void tree_dump(BinTree *tree)
{
    assert(tree);

    // FLOG("<h2>TREE [%p] DUMP:</h2>", tree);
    // FLOG("tree->n_nodes = %zu", tree->n_nodes);
    // FLOG("tree->root = %p", tree->root);

    // // с учетом 2 по \0 в константах можно не делать +2, но так надежнее)
    // char graph_dir_path[sizeof(LOG_DIRECTORY) + sizeof(GRAPH_DIRECTORY) + 2] = {};
    // if (snprintf(graph_dir_path, sizeof(graph_dir_path), "%s/%s", LOG_DIRECTORY, GRAPH_DIRECTORY) < 0)
    // {
    //     FLOG("Error: can not write graph_dir_path to buffer");
    //     return;
    // }

    // create_folder_if_not_exists(graph_dir_path);

    // char filename[MAX_FILENAME_LENGTH] = {};

    // struct timespec ts = {};
    // timespec_get(&ts, TIME_UTC);
    // struct tm *local_time = localtime(&ts.tv_sec);

    // if (snprintf(filename, MAX_FILENAME_LENGTH, "%s/%s/%04d.%02d.%02d_%02d:%02d:%02d:%03ld.png", LOG_DIRECTORY, GRAPH_DIRECTORY,
    //              local_time->tm_year + 1900, local_time->tm_mon + 1, local_time->tm_mday,
    //              local_time->tm_hour, local_time->tm_min, local_time->tm_sec, ts.tv_nsec) < 0)
    // {
    //     FLOG("Error: can not write graph filename to buf");
    //     return;
    // }

    // if (write_graph(tree, filename))
    // {
    //     FLOG("Error: cant write write graph to file %s", filename);
    //     return;
    // }

    // // открываем сам файл чтобы убрать собщения с местом и временем вызова на картинке
    // FILE *logfile = fopen(LOGFILE_NAME, "a");
    // if (!logfile)
    //     return;

    // fprintf(logfile, "\n\n");
    // fprintf(logfile, "<img src = \"%s\" alt = \"Здесь должен быть граф связного списка((\">", filename + strlen(LOG_DIRECTORY) + 1);
    // fprintf(logfile, "\n\n\n\n");

    // fclose(logfile);
}

const char *tree_get_str_error(enum BinTreeError error)
{
    return STR_BIN_TREE_ERRORS[error];
}

const char *tree_get_str_child_type(enum ChildType child_type)
{
    return STR_BIN_TREE_CHILD_TYPES[child_type];
}

const char *tree_get_str_node_data_type(enum NodeDataType data_type)
{
    return STR_BIN_TREE_NODE_DATA_TYPES[data_type];
}
