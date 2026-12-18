#ifndef BINTREE_H
#define BINTREE_H

#define DEBUG
#define LONG_DUMP
#define OPT_LOG

#include "myformat.cpp"

#ifndef LONG_DUMP_FILE_NAME
#define LONG_DUMP_FILE_NAME "LONG_DUMP"
#endif

//---------------------------------------------------------------------------------------------------------------------------------

#define _NUM(N)       new_node(TREE_NODE_VALUE_NUM, N,              NULL, NULL PASS_CURRENT_LOCATION)
#define _VAR(NAME)    new_node(TREE_NODE_VALUE_VAR, (double) (size_t) #NAME, NULL, NULL PASS_CURRENT_LOCATION)
#define _VARP(PTR)    new_node(TREE_NODE_VALUE_VAR, (double) (size_t) PTR,   NULL, NULL PASS_CURRENT_LOCATION)

#define _ADD(EXPR1, EXPR2) new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_ADD, EXPR1, EXPR2 PASS_CURRENT_LOCATION)
#define _SUB(EXPR1, EXPR2) new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_SUB, EXPR1, EXPR2 PASS_CURRENT_LOCATION)
#define _MUL(EXPR1, EXPR2) new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_MUL, EXPR1, EXPR2 PASS_CURRENT_LOCATION)
#define _DIV(EXPR1, EXPR2) new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_DIV, EXPR1, EXPR2 PASS_CURRENT_LOCATION)
#define _POW(EXPR1, EXPR2) new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_POW, EXPR1, EXPR2 PASS_CURRENT_LOCATION)
#define _LN(EXPR)          new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_LN,  NULL,  EXPR  PASS_CURRENT_LOCATION)
#define _EXP(EXPR)         new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_EXP, NULL,  EXPR  PASS_CURRENT_LOCATION)
#define _SIN(EXPR)         new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_SIN, NULL,  EXPR  PASS_CURRENT_LOCATION)
#define _COS(EXPR)         new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_COS, NULL,  EXPR  PASS_CURRENT_LOCATION)
#define _TAN(EXPR)         new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_TAN, NULL,  EXPR  PASS_CURRENT_LOCATION)
#define _COT(EXPR)         new_node(TREE_NODE_VALUE_OP, (double) TREE_OPERATION_COT, NULL,  EXPR  PASS_CURRENT_LOCATION)

#define _DIFF(EXPR) diff(EXPR PASS_CURRENT_LOCATION)
#define _DL         _DIFF(node->left)
#define _DR         _DIFF(node->right)
#define _CL         tree_node_copy(node->left PASS_CURRENT_LOCATION)
#define _CR         tree_node_copy(node->right PASS_CURRENT_LOCATION)

//---------------------------------------------------------------------------------------------------------------------------------

#ifndef tree_node_elem_t
typedef double tree_node_elem_t;
#endif

#define __TREE_TYPE_READ_PERC__ "%lg"
#define __TREE_TYPE_WRITE_PERC__ "%lg"
#define __TREE_TYPE_INIT__ NAN

enum tree_node_value_t {

    TREE_ROOT           = 0,
    TREE_NODE_VALUE_NUM = 1,
    TREE_NODE_VALUE_OP  = 2,
    TREE_NODE_VALUE_VAR = 3,
};

enum tree_node_operation_t {

    TREE_OPERATION_ADD  = 0,
    TREE_OPERATION_SUB  = 1,
    TREE_OPERATION_MUL  = 2,
    TREE_OPERATION_DIV  = 3,
    TREE_OPERATION_POW  = 4,
    TREE_OPERATION_LN   = 5,
    TREE_OPERATION_EXP  = 6,
    TREE_OPERATION_SIN  = 7,
    TREE_OPERATION_COS  = 8,
    TREE_OPERATION_TAN  = 9,
    TREE_OPERATION_COT  = 10,
};

const char * const OPERATION_NAME_LIST[11] =
{
    "+",
    "-",
    "*",
    "/",
    "^",
    "ln",
    "exp",
    "sin",
    "cos",
    "tan",
    "cot",
};

#define MAX_NUMBER_OF_VARS 100
const char * const VAR_NAME_LIST[MAX_NUMBER_OF_VARS] = {"X"};

//---------------------------------------------------------------------------------------------------------------------------------

struct tree_node_t
{
    tree_node_value_t type;
    tree_node_elem_t value;
    tree_node_t* left;
    tree_node_t* right;
    tree_node_t* parent;
};

//---------------------------------------------------------------------------------------------------------------------------------

enum tree_node_side_t
{
    TREE_NODE_SIDE_LEFT = 0,
    TREE_NODE_SIDE_RIGHT = 1,
};

//---------------------------------------------------------------------------------------------------------------------------------

enum tree_order_t
{
    TREE_PREORDER  = 1,
    TREE_INORDER   = 2,
    TREE_POSTORDER = 3,
};

//---------------------------------------------------------------------------------------------------------------------------------

#define MAX_FILENAME_LEN 100

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* tree_node_create(tree_node_value_t node_t, tree_node_elem_t value PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* new_node(tree_node_value_t type, tree_node_elem_t value, tree_node_t* left, tree_node_t* right PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_destroy(tree_node_t* tree_node_ptr, bool do_recursively PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_link(tree_node_t* parent_node_ptr, tree_node_t* daughter_node_ptr, tree_node_side_t side PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_detach(tree_node_t* node_to_detach_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_value_change(tree_node_t* tree_node_ptr, tree_node_elem_t new_value PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

unsigned tree_depth_search(tree_node_t* tree_node_ptr, unsigned current_rank PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_dump_in_html(tree_node_t* tree_root_ptr, const char* html_file_name, const char* png_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_dump_dot_file_generate(tree_node_t* tree_root_ptr, const char* dot_file_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_dump_in_png(tree_node_t* tree_root_ptr, const char* png_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

int expr_dump_in_latex(const char* latex_f_name, tree_node_t* root_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void log_latex_create(const char* latex_f_name PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

int log_latex_close(const char* latex_f_name PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void log_latex_dump(const char* latex_f_name, tree_node_t* root_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_write_preorder(FILE* write_file, tree_node_t* tree_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_write_inorder(FILE* write_file, tree_node_t* tree_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

void tree_write_postorder(FILE* write_file, tree_node_t* tree_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* parse_preorder(char** source_data_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* read_tree(FILE* preorder_data, tree_order_t read_t PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* parse_inorder(char** inorder_data_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* parse_postorder(char** inorder_data_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* diff(tree_node_t* node PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* tree_node_copy(tree_node_t* node PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

double evaluate_tree(tree_node_t* root, double var_value, bool eval_funcs PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

int expr_optimization(tree_node_t* node);

//---------------------------------------------------------------------------------------------------------------------------------

void plot_expression(tree_node_t* expr, int domain_start, int domain_end, double step, const char* name);

#endif
