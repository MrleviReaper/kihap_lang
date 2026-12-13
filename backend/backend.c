#include <ctype.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { RAM = 625, MAX_LABELS = 100, MAX_CODE = 1000, MAX_NODES = 4096 };

typedef struct Node {
    char op[16];
    int value;
    struct Node *left, *right;
} Node;

static FILE *input;
static Node nodes[MAX_NODES];
static int count, line = 1;
static char token[512];

static void fail(const char *message)
{
    fprintf(stderr, "AST line %d: %s\n", line, message);
    exit(EXIT_FAILURE);
}

static void next(void)
{
    int c;
    do {
        c = fgetc(input);
        if (c == '\n') line++;
    } while (isspace(c));

    size_t n = 0;
    if (c == '(' || c == ')') {
        token[n++] = (char)c;
    } else {
        while (c != EOF && !isspace(c) && c != '(' && c != ')') {
            if (n + 1 >= sizeof token || !c) fail("invalid token");
            token[n++] = (char)c;
            c = fgetc(input);
        }
        if (c != EOF) ungetc(c, input);
    }
    token[n] = 0;
}

static void expect(const char *s)
{
    if (strcmp(token, s)) fail(s);
    next();
}

static int number(void)
{
    char *end;
    long x = strtol(token, &end, 10);
    if (!token[0] || *end || x < INT_MIN || x > INT_MAX) fail("expected integer");
    next();
    return (int)x;
}

static int is(const Node *n, const char *op)
{
    return n && strcmp(n->op, op) == 0;
}

static Node *read_node(int depth)
{
    if (!strcmp(token, "NIL")) {
        next();
        return NULL;
    }
    expect("(");
    if (depth > 1024 || count == MAX_NODES) fail("tree too large");
    Node *n = &nodes[count++];
    if (strlen(token) >= sizeof n->op) fail("bad operator");
    strcpy(n->op, token);
    next();
    if (is(n, "NUM")) {
        n->value = number();
    } else if (is(n, "ID")) {
        number(); // Index in NAMES. Binding uses the second, unique ID.
        n->value = number();
        if (n->value < 0) fail("negative ID");
    } else {
        n->left = read_node(depth + 1);
        n->right = read_node(depth + 1);
    }
    expect(")");
    return n;
}

static Node *read_tree(void)
{
    next();
    if (!strcmp(token, "AST")) {
        int c;
        while ((c = fgetc(input)) != '\n' && c != EOF) {}
        line++;
        next();
    }
    expect("(");
    expect("NAMES");
    while (!strcmp(token, "(")) {
        next();
        number();
        next();
        expect(")");
    }
    expect(")");
    Node *root = read_node(0);
    if (token[0] || ferror(input)) fail("bad end of file");
    return root;
}

static char assembly[65536];
static size_t used;
static int words, labels, serial;
static Node *functions[MAX_LABELS];
static int nfunc, locals[RAM], nlocal, current;

static void emit(const char *fmt, ...)
{
    if (*fmt == ':') {
        if (++labels > MAX_LABELS) fail("assembler label limit");
    } else {
        words += strchr(fmt, ' ') ? 2 : 1;
        if (words >= MAX_CODE) fail("assembler code limit");
    }
    va_list ap;
    va_start(ap, fmt);
    int len = vsnprintf(assembly + used, sizeof assembly - used, fmt, ap);
    va_end(ap);
    if (len < 0 || (size_t)len + 1 >= sizeof assembly - used) fail("assembly too long");
    used += (size_t)len;
    assembly[used++] = '\n';
}

static int id(Node *n)
{
    if (!is(n, "ID")) fail("expected ID");
    return n->value;
}

static int slot(Node *n, int declare)
{
    int key = id(n);
    for (int i = 0; i < nlocal; i++) {
        if (locals[i] == key) {
            if (declare) fail("duplicate variable ID");
            return i;
        }
    }
    if (!declare || nlocal == RAM) fail("invalid variable or RAM exhausted");
    locals[nlocal] = key;
    return nlocal++;
}

static void collect(Node *n)
{
    if (!n) return;
    if (is(n, "VAR")) slot(n->left, 1);
    collect(n->left);
    collect(n->right);
}

static int find_function(Node *name)
{
    int key = id(name);
    for (int i = 0; i < nfunc; i++)
        if (id(functions[i]->left->left) == key) return i;
    return -1;
}

// The VM scales int literals by 1000. Keep fractional results in the VM.
static int fits_literal(long long value)
{
    return value >= INT_MIN / 1000 && value <= INT_MAX / 1000;
}

static void expression(Node *n)
{
    if (!n) fail("missing expression");
    if (is(n, "NUM")) {
        if (!fits_literal(n->value))
            fail("literal outside VM fixed-point range");
        emit("PUSH %d", n->value);
    } else if (is(n, "ID")) {
        emit("PUSH [%d]", slot(n, 0));
    } else if (is(n, "CALL")) {
        int f = find_function(n->left);
        if (f < 0 || !!functions[f]->left->right != !!n->right)
            fail("unknown function or wrong argument count");
        if (n->right) expression(n->right);
        emit("CALL :f%d", f);
        emit("PUSH DX");
    } else if (is(n, "SQRT")) {
        expression(n->left);
        emit("SQRT");
    } else {
        expression(n->left);
        expression(n->right);
        if (is(n, "+")) emit("ADD");
        else if (is(n, "-")) emit("SUB");
        else if (is(n, "*")) emit("MUL");
        else if (is(n, "/")) emit("DIV");
        else fail("unknown expression");
    }
}

static int literal(Node *n, int value)
{
    return is(n, "NUM") && n->value == value;
}

static Node *simplify_expression(Node *n)
{
    Node *a = n->left, *b = n->right;
    if (!a) return n;
    if (is(n, "SQRT") && is(a, "NUM") && a->value >= 0 && fits_literal(a->value)) {
        int root = 0;
        while (root * root < a->value) root++;
        if (root * root == a->value) {
            a->value = root;
            return a;
        }
    }
    if (!b) return n;

    // Drop only neutral constants. Even 0 * f() must still execute f().
    if ((is(n, "+") || is(n, "-")) && literal(b, 0)) return a;
    if ((is(n, "*") || is(n, "/")) && literal(b, 1)) return a;
    if (is(n, "+") && literal(a, 0)) return b;
    if (is(n, "*") && literal(a, 1)) return b;
    if (!is(a, "NUM") || !is(b, "NUM")) return n;

    long long x = a->value, y = b->value, result;
    if (!fits_literal(x) || !fits_literal(y)) return n;
    if (is(n, "+")) result = x + y;
    else if (is(n, "-")) result = x - y;
    else if (is(n, "*")) result = x * y;
    else if (is(n, "/") && y != 0 && x % y == 0) result = x / y;
    else return n;
    if (!fits_literal(result)) return n;
    a->value = (int)result;
    return a;
}

static int constant_condition(Node *test)
{
    if (!test || !is(test->left, "NUM") || !is(test->right, "NUM")) return -1;
    int x = test->left->value, y = test->right->value;
    if (!fits_literal(x) || !fits_literal(y)) return -1;
    if (is(test, "<")) return x < y;
    if (is(test, ">")) return x > y;
    if (is(test, "==")) return x == y;
    if (is(test, "!=")) return x != y;
    return -1;
}

static int is_branches(Node *n)
{
    return is(n, "IF-ELSE") || is(n, "IF_ELSE");
}

static Node *optimize(Node *n)
{
    if (!n) return NULL;
    int nested = is(n, "STMT") && is(n->left, "STMT");
    n->left = optimize(n->left);
    if (nested && !n->left) return optimize(n->right);
    if (is(n, "STMT") && (is(n->left, "RET") || is(n->left, "BREAK"))) {
        n->right = NULL;
        return n;
    }
    n->right = optimize(n->right);
    if (!is(n, "STMT")) return simplify_expression(n);

    Node *stmt = n->left;
    if (!is(stmt, "IF") && !is(stmt, "WHILE")) return n;
    int truth = constant_condition(stmt->left);
    if (truth < 0) return n;
    if (is(stmt, "WHILE")) return truth ? n : n->right;
    Node *branches = stmt->right;
    if (!is_branches(branches)) fail("missing branches");
    // Keep the selected block nested so its statement chain stays intact.
    n->left = truth ? branches->left : branches->right;
    return n->left ? n : n->right;
}

static void branch_false(Node *n, int target)
{
    if (!n) fail("missing condition");
    expression(n->left);
    expression(n->right);
    if (is(n, "<")) emit("JAE :L%d", target);
    else if (is(n, ">")) emit("JBE :L%d", target);
    else if (is(n, "==")) emit("JNE :L%d", target);
    else if (is(n, "!=")) emit("JE :L%d", target);
    else fail("invalid comparison");
}

static void block(Node *list, int stop)
{
    for (; list; list = list->right) {
        if (!is(list, "STMT") || !list->left) fail("expected statement");
        Node *n = list->left;
        Node *a = n->left, *b = n->right;
        if (is(n, "STMT")) {
            block(n, stop);
        } else if (is(n, "VAR") || is(n, "=")) {
            if (!b && is(n, "VAR")) emit("PUSH 0");
            else expression(b);
            emit("POP [%d]", slot(a, 0));
        } else if (is(n, "INPUT")) {
            emit("IN");
            emit("POP [%d]", slot(a, 0));
        } else if (is(n, "OUTPUT")) {
            expression(a);
            emit("OUT");
        } else if (is(n, "RET")) {
            expression(a);
            emit("POP DX");
            emit("JMP :r%d", current);
        } else if (is(n, "CALL")) {
            expression(n);
            emit("POP AX");
        } else if (is(n, "BREAK")) {
            if (!stop) fail("break outside loop");
            emit("JMP :L%d", stop);
        } else if (is(n, "WHILE")) {
            int start = ++serial;
            int end = ++serial;
            emit(":L%d", start);
            branch_false(a, end);
            block(b, end);
            emit("JMP :L%d", start);
            emit(":L%d", end);
        } else if (is(n, "IF")) {
            if (!is_branches(b)) fail("missing branches");
            int other = ++serial;
            branch_false(a, other);
            block(b->left, stop);
            if (b->right) {
                int end = ++serial;
                emit("JMP :L%d", end);
                emit(":L%d", other);
                block(b->right, stop);
                emit(":L%d", end);
            } else emit(":L%d", other);
        } else fail("unknown statement");
    }
}

static void generate(Node *root)
{
    for (Node *p = root; p; p = p->right) {
        Node *f = p->left;
        if (!is(p, "FUNC_STMT") || !is(f, "FUNC") || !is(f->left, "FUNC_HEADER"))
            fail("invalid function");
        if (nfunc >= MAX_LABELS / 2 || find_function(f->left->left) >= 0)
            fail("too many functions or duplicate ID");
        functions[nfunc++] = f;
    }
    if (!nfunc || functions[nfunc-1]->left->right) fail("expected argumentless entry");
    emit("CALL :f%d", nfunc - 1);
    emit("HLT");
    for (current = 0; current < nfunc; current++) {
        Node *f = functions[current];
        Node *arg = f->left->right;
        nlocal = 0;
        if (arg) slot(arg, 1);
        collect(f->right);
        emit(":f%d", current);
        // Save the RAM slots this function can overwrite, including on recursion.
        if (arg) emit("POP AX");
        for (int i = 0; i < nlocal; i++) emit("PUSH [%d]", i);
        if (arg) {
            emit("PUSH AX");
            emit("POP [0]");
        }
        block(f->right, 0);
        emit("PUSH 0");
        emit("POP DX");
        emit(":r%d", current);
        for (int i = nlocal; i > 0; i--) emit("POP [%d]", i-1);
        emit("RET");
    }
}

int main(int argc, char **argv)
{
    int skip = argc == 4 && !strcmp(argv[1], "--no-opt");
    if (skip) {
        argv++;
        argc--;
    }
    if (argc != 3 || !strcmp(argv[1], argv[2])) {
        fprintf(stderr, "Usage: backend [--no-opt] input.ast output.asm\n");
        return 1;
    }
    input = fopen(argv[1], "r");
    if (!input) { perror(argv[1]); return 1; }
    Node *root = read_tree();
    fclose(input);
    if (!skip) root = optimize(root);
    generate(root);
    FILE *out = fopen(argv[2], "w");
    if (!out) { perror(argv[2]); return 1; }
    size_t written = fwrite(assembly, 1, used, out);
    if (fclose(out) || written != used) { perror(argv[2]); return 1; }
    return 0;
}
