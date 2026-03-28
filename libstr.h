#define ENOLIBSTR 1

#define STR_PRINT(s) printf("%.*s\n", STR_ARGS(s);
#define STR_ARGS(s) (int)s->len+1, s->elems);

typedef struct {
	char   *elems;
	size_t len;
} str_t;

int str(str_t *str, const char *charptr);
void str_chop_left(str_t *str, size_t amount);
void str_chop_right(str_t *str, size_t amount);
void str_trim_right(str_t *str);
void str_trim_left(str_t *str);
void str_trim(str_t *str);
str_t *str_tcpy(str_t *str);
str_t *str_slice(str_t *str, size_t start, size_t end);
int str_view_diff(str_t *s1, str_t *s2, size_t start);
int str_view_contains(str_t *s1, str_t *s2);

