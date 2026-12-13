#include "differentiator.h"
#include "myformat.cpp"

// TODO: СДЕЛАТЬ РЕФАКТОРИНГ ЧЕРЕЗ ЮНИОН


// сначала обьявляем все ресурсные переменные нулями
//
// по ходу функции аллоцируем, проверяем что аллоцировано через ифы
//
// в конце проверяем: если переенная ненулевая, то освобождаем


int main() {

    log_latex_create(LONG_DUMP_FILE_NAME PASS_CURRENT_LOCATION);

    // tree_node_t* expr = _ADD(_MUL(_NUM(2), _VAR), _POW(_NUM(6), _VAR));
    tree_node_t* expr = _EXP(_MUL(_NUM(2), _VAR));

    expr_dump_in_latex("EXPR", expr PASS_CURRENT_LOCATION);
    tree_dump_in_html(expr, "GOVNO.html", "EXPR.png", expr PASS_CURRENT_LOCATION);

    // FILE* inorder_file = fopen("inorder.txt", "w");
    // tree_write_inorder(inorder_file, expr PASS_CURRENT_LOCATION);
    // fclose(inorder_file);

    tree_node_t* dif = _DIFF(expr);
    expr_dump_in_latex("DIFF", dif PASS_CURRENT_LOCATION);
    tree_dump_in_html(dif, "GOVNO.html", "DIFF.png", dif PASS_CURRENT_LOCATION);

    tree_node_destroy(expr, true PASS_CURRENT_LOCATION);

    // tree_dump_in_png(dif, "DIFF.png", dif PASS_CURRENT_LOCATION);
    tree_node_destroy(dif, true PASS_CURRENT_LOCATION);

    log_latex_close(LONG_DUMP_FILE_NAME PASS_CURRENT_LOCATION);
}
