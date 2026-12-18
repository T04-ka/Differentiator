#include "differentiator.h"
#include "myformat.cpp"

// TODO: СДЕЛАТЬ РЕФАКТОРИНГ ЧЕРЕЗ ЮНИОН


// сначала обьявляем все ресурсные переменные нулями
//
// по ходу функции аллоцируем, проверяем что аллоцировано через ифы
//
// в конце проверяем: если переенная ненулевая, то освобождаем


int main() {

    char* names = (char*) calloc(1, 100);
    strcat(names, "hui");
    strcat(names + 5, "zalupa");
    log_latex_create(LONG_DUMP_FILE_NAME PASS_CURRENT_LOCATION);
    $s(names);
    $s(names + 5);
    // tree_node_t* expr = _ADD(_MUL(_NUM(2), _VARP(names)), _POW(_NUM(6), _VARP(names + 5)));
    // tree_node_t* expr = _ADD(_MUL(_NUM(2), _VAR(x)), _POW(_NUM(6), _VAR(x)));
    tree_node_t* e1 = _SIN(_ADD(_MUL(_NUM(15), _POW(_VAR(x), _NUM(3))), _NUM(9)));
    tree_node_t* e2 = _POW(_COS(_SUB(_MUL(_NUM(15), _VAR(x)), _NUM(7))), _NUM(3));
    tree_node_t* expr = _ADD(e1, e2);
    // tree_node_t* expr = _COS(_VAR(x));
    // tree_node_t* expr = _MUL(_NUM(-1), _VAR(x));
    // tree_node_t* expr = _MUL(_VAR(x), _NUM(2));
    // tree_node_t* expr = _ADD(_NUM(2), _VAR(x));
    // FILE* inorder_file = fopen("inorder.txt", "w");
    // tree_write_inorder(inorder_file, expr PASS_CURRENT_LOCATION);
    // fclose(inorder_file);
    expr_dump_in_latex("EXPR", expr PASS_CURRENT_LOCATION);
    // tree_dump_in_html(expr, "GOVNO.html", "EXPR.png", expr PASS_CURRENT_LOCATION);

    plot_expression(expr, -10, 10, 0.1, "PLOT_EXPR.pdf");

    tree_node_t* dif = _DIFF(expr);
    expr_dump_in_latex("DIFF", dif PASS_CURRENT_LOCATION);
    // tree_dump_in_html(dif, "GOVNO.html", "DIFF.png", dif PASS_CURRENT_LOCATION);

    expr_optimization(dif);
    // tree_dump_in_html(dif, "GOVNO.html", "DIFF_OPT.png", dif PASS_CURRENT_LOCATION);
    expr_dump_in_latex("DIFF_OPT", dif PASS_CURRENT_LOCATION);

    tree_node_destroy(expr, true PASS_CURRENT_LOCATION);

    // tree_dump_in_png(dif, "DIFF.png", dif PASS_CURRENT_LOCATION);
    tree_node_destroy(dif, true PASS_CURRENT_LOCATION);

    log_latex_close(LONG_DUMP_FILE_NAME PASS_CURRENT_LOCATION);

    free(names);
}
