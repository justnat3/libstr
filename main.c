#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<errno.h>
#include<ctype.h>

#define EARGINVALID 1

typedef struct str_t {
	char   *elems;
	size_t len;
} str_t;

int str(str_t *str, const char *charptr) {
	if (!str || !charptr) return -EARGINVALID;
	str->elems = strdup(charptr);
	if (!str->elems) return -ENOMEM;
	str->len = strlen(charptr);
	return 0;
}

void chop_left(str_t *str, size_t amount) {
	if (!str || !str->elems) return;
	if (((int)str->len - (int)amount) < 0) return; // overflow
	str->elems += amount;
	str->len -= amount;
}

void chop_right(str_t *str, size_t amount) {
	if (!str || !str->elems) return;
	if (((int)str->len - (int)amount) < 0) return; // overflow
	str->elems[str->len-1] -= amount;
	str->len -= amount;
}

void str_trim_right(str_t *str) {
	size_t p = str->len-1;
	while (p > 0 && isspace(str->elems[p])) {
		chop_right(str, 1); p--;
	}
}

void str_trim_left(str_t *str) {
	size_t p = 0;
	while (p < str->len && isspace(str->elems[0])) {
		chop_left(str, 1); p++;
	}
}

void str_trim(str_t *str) { str_trim_left(str); str_trim_right(str); }

void str_free(str_t *str) { free(str->elems); free(str); }

str_t *str_tcpy(str_t *str) {
	if (!str) return str;
	str_t *dst = malloc(sizeof(str_t));
	dst->len = str->len;

	dst->elems = malloc(sizeof(char)*str->len);
	memcpy(dst->elems, str->elems, str->len);
	return dst;
}

void str_slice(str_t *str, size_t start, size_t end) { 
	str_t *cpy = str_tcpy(str);
	cpy->elems = &cpy->elems[start];
	cpy->len = end;
	str_free(cpy);
}

int contains_const(str_t *str, const char *charptr) {
	str_slice(str, 0, 5);
	return 0;
}


int main(void) {
	str_t *mystr = malloc(sizeof(str_t));
	if (!mystr) return -ENOMEM;
	int s = str(mystr, "		Hello 	World			");
	if (s) return s;
	
	str_trim(mystr);
	printf("|%d|%.*s|\n",
		(int)mystr->len, (int)mystr->len, mystr->elems);
	return 0;
}

