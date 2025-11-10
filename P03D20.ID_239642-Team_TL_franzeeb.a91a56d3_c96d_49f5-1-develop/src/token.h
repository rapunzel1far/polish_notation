// === Типы токенов ===
typedef enum {
    TOKEN_NUMBER,    // 0
    TOKEN_X,         // 1
    OP_PLUS,         // 2
    OP_MINUS,        // 3
    OP_MULTIPLY,     // 4
    OP_DIVIDE,       // 5
    TOKEN_LPAREN,    // 6
    TOKEN_RPAREN,    // 7
    FUNC_SIN,        // 8
    FUNC_COS,        // 9
    FUNC_TAN,        // 10
    FUNC_CTG,        // 11
    FUNC_SQRT,       // 12
    FUNC_LN,         // 13
    OP_UNARY_MINUS,  // 14
    TOKEN_UNKNOWN    // 15
} TokenType;

// === Структуры данных ===
struct token {
    int id;
    int meaning;
};
struct stack {
    int id;
    int meaning;
};

int tokenize(const char *input, struct token *tokens, int max_tokens);
int is_digit(char c);
int is_alpha(char c);
int is_alnum(char c);
int is_space(char c);
TokenType get_function_type(const char *str);
int tokenize(const char *input, struct token *tokens, int max_tokens);
int process_operator(const char *input, int *pos, struct token *tokens, int *tcount, TokenType prev_type);
int process_identifier(const char *input, int *pos, struct token *tokens, int *tcount);
int process_number(const char *input, int *pos, struct token *tokens, int *tcount);