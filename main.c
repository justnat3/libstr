#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<errno.h>
#include<ctype.h>

#define EARGINVALID 1

#define STR_PRINT(s) printf("%.*s\n", STR_ARGS(s);
#define STR_ARGS(s) (int)s->len+1, s->elems);

typedef struct str_t {
	char   *elems;
	size_t len;
} str_t;

void str_free(str_t *str) { free(str->elems); free(str); }
int str(str_t *str, const char *charptr) {
	if (!str || !charptr) return -EARGINVALID;
	str->elems = strdup(charptr);
	if (!str->elems) return -ENOMEM;
	str->len = strlen(charptr);
	return 0;
}

void str_chop_left(str_t *str, size_t amount) {
	if (!str || !str->elems) return;
	if (((int)str->len - (int)amount) < 0) return; // overflow
	str->elems += amount;
	str->len -= amount;
}

void str_chop_right(str_t *str, size_t amount) {
	if (!str || !str->elems) return;
	if (((int)str->len - (int)amount) < 0) return; // overflow
	str->len -= amount;
}

void str_trim_right(str_t *str) {
	size_t p = str->len; 
	while (p > 0 && (isspace(str->elems[p]) || '\0' == str->elems[p])) {
		str_chop_right(str, 1); p--;
	}
}

void str_trim_left(str_t *str) {
	while (isspace(str->elems[0])) {
		str_chop_left(str, 1); str->elems++;
	}
}

void str_trim(str_t *str) { str_trim_left(str); str_trim_right(str); }

void str_view_cmp(str_t *s1, str_t *s2) { 

}

str_t *str_tcpy(str_t *str) {
	if (!str) return str;
	str_t *dst = malloc(sizeof(str_t));
	dst->len = str->len;

	dst->elems = malloc(sizeof(char)*str->len);
	memcpy(dst->elems, str->elems, str->len);
	return dst;
}

str_t *str_slice(str_t *str, size_t start, size_t end) { 
	str_t *cpy = str_tcpy(str);
	cpy->elems = &cpy->elems[start];
	cpy->len = end;
	return cpy;
}


int main(void) {
	str_t *mystr = malloc(sizeof(str_t));
	if (!mystr) return -ENOMEM;
	int s = str(mystr, "		Hello World			");
	if (s) return s;
	
	str_trim(mystr);
	STR_PRINT(mystr);
		
	return 0;
}

