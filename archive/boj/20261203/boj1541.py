import sys
import re
input = lambda: sys.stdin.readline().rstrip()

s = input()

# tokens = re.findall(r'\d+|[^\d]', s)
tokens = re.split(r'([+\-])', s)

ans = 0
temp = 0
for token in tokens[::-1]:
    if(token.isdigit()):
        temp += int(token)

    elif(token == '-'):
        ans -= temp
        temp = 0
ans += temp

print(ans)
