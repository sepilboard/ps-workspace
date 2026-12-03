import sys
input = lambda: sys.stdin.readline().rstrip()

s = input()
N = len(s)

rem = float('inf')
for center in range(N):
    itv = 0
    flag = True
    while(0 <= center - itv and center + itv < N):
        if(s[center - itv] != s[center + itv]):
            flag = False
            break
        itv += 1
    if(flag):
        itv -= 1
        rem = min(rem, N-(2*itv+1))

for i in range(N-1):
    l = i
    r = i+1
    flag = True
    while(0 <= l and r < N):
        if(s[l] != s[r]):
            flag = False
            break
        l -= 1
        r += 1
    if(flag):
        r -= 1
        l += 1
        rem = min(rem, N-(r-l+1))

print(N+rem)