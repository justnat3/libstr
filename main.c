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
	// TODO(reed): does not protect against remove beyond the len
	str->elems += amount;
	str->len -= amount;
}

void chop_right(str_t *str, size_t amount) {
	if (!str || !str->elems) return;
	// TODO(reed): does not protect against remove beyond the len
	str->elems[str->len-1] -= amount;
	str->len -= amount;
}

void trim_right(str_t *str) {
	size_t p = str->len-1;
	while (p > 0 && isspace(str->elems[p])) {
		chop_right(str, 1); p--;
	}
}

void trim_left(str_t *str) {
	size_t p = 0;
	while (p < str->len && isspace(str->elems[0])) {
		chop_left(str, 1); p++;
	}
}

void trim(str_t *str) { trim_left(str); trim_right(str); }

int main(void) {
	str_t *mystr = malloc(sizeof(str_t));
	if (!mystr) return -ENOMEM;
	int s = str(mystr, "		Hello 	World			");
	if (s) return s;
	
	trim(mystr);
	printf("|%d|%.*s|\n",
		(int)mystr->len, (int)mystr->len, mystr->elems);
	return 0;
}

