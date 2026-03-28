#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<errno.h>
#include<ctype.h>

#define ENOLIBSTR 1

#define STR_PRINT(s) printf("%.*s\n", STR_ARGS(s);
#define STR_ARGS(s) (int)s->len+1, s->elems);

typedef struct {
	char   *elems;
	size_t len;
} str_t;

void str_free(str_t *str) { free(str->elems); free(str); }
str_t *str_alloc(const char *charptr) {
	str_t *str = malloc(sizeof(str_t));
	if (!str || !charptr) return NULL;
	str->elems = strdup(charptr);
	if (!str->elems) return NULL;
	str->len = strlen(charptr);
	return str;
}

int str(str_t *str, const char *charptr) {
	if (!str || !charptr) return -ENOLIBSTR;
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

//int str_view_startswith(str_t *s1, str_t *s2);
int str_view_diff(str_t *s1, str_t *s2, size_t start) {
	int c = 0;
	int p = 0;
	char *s1tmp = s1->elems;
	char *s2tmp = s2->elems;
	do {
		if (*s1tmp  == *s2tmp) {
			c++;
			//printf("|change %d|char %c|matched %c|\n", c, *s1tmp, *s2tmp);
			s2tmp++;
		} 
		s1tmp++; 
		p++;
	} while ( p < s1->len+1); //TODO(reed): we have to do +1 on everything, fix me
	  			  // I wish it was one or the other. :(

	if (0 <= c) return -1;
	return c;
}

int str_view_contains(str_t *s1, str_t *s2) {
	if (s1->len < s2->len) return -1;
	for (size_t i = 0; i < s1->len; ++i) {
		if (s1->elems[i] == s2->elems[0]) {
			int diff = str_view_diff(s1, s2, i);
			printf("%d", diff);
			return diff;
		}
	}
	return -1;
}

int main(void) {
	str_t *s = str_alloc("		Hello World			");
	if (!s) return 1;
	
	str_trim(s);
	int ret = str_view_contains(s, str_alloc("World"));
	printf("|ret %d|", ret);
	STR_PRINT(s);
		
	return 0;
}

