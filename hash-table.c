// http://jesus12.tistory.com/entry/C%EC%96%B8%EC%96%B4-%ED%95%B4%EC%89%AChash-%EC%9D%B4%ED%95%B4%ED%95%98%EA%B8%B0

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define BK 10
#define SL 1
int hashtable[BK][SL];
bool occupied[BK];
 
int hash(int key)
{
    int bucket = key % BK;
    return bucket < 0 ? bucket + BK : bucket;
}
  
bool AddKey(int key)
{
    int bucket;
 
    bucket = hash(key);
    if (occupied[bucket]) return hashtable[bucket][0] == key;
    hashtable[bucket][0] = key;
    occupied[bucket] = true;
    return true;
}
  
int FindKey(int key)
{
    int bucket;
 
    bucket = hash(key);
    return occupied[bucket] && hashtable[bucket][0] == key;
}
  
/* Read one complete whitespace-delimited integer, rejecting overflow and
 * trailing non-numeric characters instead of relying on scanf("%d"). */
static bool read_key(int *key)
{
    char token[sizeof(int) * CHAR_BIT + 3];
    size_t len = 0;
    int ch;
    do {
        ch = getchar();
    } while (ch != EOF && isspace(ch));

    while (ch != EOF && !isspace(ch)) {
        if (len == sizeof(token) - 1 || ch == '\0') return false;
        token[len++] = (char)ch;
        ch = getchar();
    }
    if (len == 0 || ferror(stdin)) return false;
    token[len] = '\0';

    char *end;
    errno = 0;
    long value = strtol(token, &end, 10);
    if (errno == ERANGE || end != token + len ||
        value < INT_MIN || value > INT_MAX) return false;
    *key = (int)value;
    return true;
}

int main(void)
{
    int i, key;
  
    for (i = 0; i < 5; i++)
    {
        printf("%d번째 값을 입력하세요 : ", i + 1);
        if (!read_key(&key)) return 1;
        if (!AddKey(key)) puts("Collision: bucket already occupied.");
    }
    printf("검색할 키를 입력하세요 : ");
    if (!read_key(&key)) return 1;
    if (FindKey(key))
    {
        puts("검색되었습니다.");
    }
    else
    {
        puts("입력하신 값은 없습니다..");
    }
    return 0;
}
