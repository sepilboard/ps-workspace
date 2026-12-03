import sys
input = lambda: sys.stdin.readline().rstrip()

N = int(input())

a = list()

for i in range(N):
    a.append(input())

cnt = 0
ans = None

for str in a:
    str_cnt = a.count(str)
    if(cnt < str_cnt):
        cnt = str_cnt
        ans = str

    elif(cnt == str_cnt and (ans is None or ans > str)):
        ans = str

print(ans)

