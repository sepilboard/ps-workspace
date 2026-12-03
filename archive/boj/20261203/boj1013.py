import sys
import re
input = lambda: sys.stdin.readline().rstrip()

def solve():
    s = input()
    if re.fullmatch(r'(100+1+|01)+', s):
        print('YES')
    else:
        print('NO')

for _ in range(int(input())):
    solve()