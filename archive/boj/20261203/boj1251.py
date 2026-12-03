import sys
input = lambda: sys.stdin.readline().rstrip()

str = input()
n = len(str)

ans = None

for i in range(1, n-1):
    for j in range(i+1, n):
        res = str[:i][::-1] + str[i:j][::-1] + str[j:][::-1]
        # print(res)
        if(ans is None or ans > res):
            ans = res

print(ans)


