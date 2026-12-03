import sys
input = lambda: sys.stdin.readline().rstrip()

a, b = input().split()
N = len(a)

# ans = float('inf')
# for start in range(len(b)-N+1):
#     cnt = 0
#     for i in range(N):
#         if(a[i] != b[start+i]):
#                cnt += 1

#     ans = min(ans, cnt)


# ans = float('inf')
# for start in range(len(b)-N+1):
#     cnt = sum(x != y for x, y in zip(a, b[start:start+N]))
#     ans = min(ans, cnt)
    
ans = min(sum(x != y 
              for x, y in zip(a, b[start : start+N])) 
              for start in range(len(b)-N+1))
    
print(ans)
