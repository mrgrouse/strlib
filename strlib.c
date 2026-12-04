#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  char *data;
  uint32_t len;
} string;

uint32_t c_strlen(char *str) {
  uint32_t i = 0;
  for (i = 0; str[i] != '\0'; i++)
    ;
  return i;
}

// turn cstring into string
string stringize(char *s) { return (string){.data = s, .len = c_strlen(s)}; }

void print_str(string str) {
  printf("len: %u ", str.len);
  for (int i = 0; i < str.len; i++) {
    putchar(str.data[i]);
  }
}

// returns success if strings match
int str_cmp(string s1, string s2) {
  if (s1.len != s2.len) {
    return EXIT_FAILURE;
  }
  for (int i = 0; i < s1.len; i++) {
    if (s1.data[i] != s2.data[i])
      return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

// returns string structure of slice of s from a to b
string take_slice(string s, uint32_t a, uint32_t b) {
  return (b > s.len) ? (string){.data = s.data + a, .len = s.len - a}
                     : (string){.data = s.data + a, .len = b - a};
}

/* returns index in s.data in which sub is found and begins at.
 * if sub is not found, it returns s.len + 1
 * this isn't the best way to do this but i have yet to find a better method
 */
uint32_t str_pbrk(string s, string sub) {
  int i = 0;
  for (i = 0; i <= s.len; i++) {
    if (str_cmp(take_slice(s, i, i + sub.len), sub) == EXIT_SUCCESS) {
      return i;
    }
  }
  return i;
}

// remove trailing whitespace
string str_rtw(string str) {
  if (str.len <=
      0) // check for empty, < 0 shouldn't be possible but you never know
    return str;

  int i = str.len;
  while (str.data[i] == ' ') {
    --i;
  }
  return (string){.data = str.data, .len = i + 1};
}

// remove leading whitespace
string str_rlw(string str) {
  if (str.len <= 0) // check for empty
    return str;

  int i = 0; // not including null char
  while (str.data[i] == ' ') {
    i++;
  }
  return (string){.data = str.data + (sizeof(str.data[0]) * i),
                  .len = str.len - i};
}

/* concatenating s2 onto s1,
 * returning it, not modifying by reference
 */
string str_cat(string s1, string s2) {
  char data[s1.len + s2.len];

  for (int i = 0; i < s1.len; i++) {
    data[i] = s1.data[i];
  }

  for (int i = 0; i < s2.len; i++) {
    data[i + s1.len] = s2.data[i];
  }

  return (string){.data = data, .len = s1.len + s2.len};
}

int main(int argc, char *argv[]) {
  /*if (argc != 3)
    return EXIT_FAILURE;

  for (int i = 0; i < argc; i++) {
    print_str((string){.data = argv[i], .len = c_strlen(argv[i])});
    putchar('\n');
  }

  // example of c_strlen
  printf("c_strlen(argv[1]) = %u\n", c_strlen(argv[1]));

  // example of strcmp and stringize
  printf("str_cmp(argv[1], argv[2]) = %d\n",
         str_cmp(stringize(argv[1]), stringize(argv[2])));

  // one example of string construction
  string example_str = {
      .data = "uhhhh",
      .len = c_strlen(example_str.data),
  };

  print_str(example_str);

  putchar('\n');

  // removing trailing whitespace from string
  print_str(str_rtw(stringize("yeah!!!!!     ")));

  putchar('\n');

  // removing leading whitespace from string
  print_str(str_rlw(stringize("     yeah!!!!!")));

  putchar('\n');

  // concatenating two strings
  print_str(str_cat(stringize("this is "), stringize("my string.")));

  putchar('\n');*/

  string bigstr = stringize("bigstringhere");
  printf("big string:\n");
  print_str(bigstr);
  putchar('\n');

  string substr = stringize("string");
  printf("substring:\n");
  print_str(substr);
  putchar('\n');

  printf("substring result: %u", str_pbrk(bigstr, substr));

  return EXIT_SUCCESS;
}
