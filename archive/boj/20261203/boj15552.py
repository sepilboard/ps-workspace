import sys
input = lambda: sys.stdin.readline().rstrip()

def solve():
    a, b = map(int, input().split())
    print(a+b)

for _ in range(int(input())):
    solve()
    

