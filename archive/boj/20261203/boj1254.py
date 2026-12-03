import sys
input = lambda: sys.stdin.readline().rstrip()

s = input()
N = len(s)

# rem = float('inf')
# for center in range(N//2, N):
#     itv = 0
#     flag = True
#     while(center+itv < N):
#         if(s[center-itv] != s[center+itv]):
#             flag = False
#             break

#         itv += 1
#     if(flag):
#         rem = min(rem, N-(2*(itv-1)+1))

# for i in range((N+1)//2, N):
#     l = i-1
#     r = i
#     flag = True
#     while(0<=l and r<N):
#         if(s[l] != s[r]):
#             flag = False
#             break
#         l -= 1
#         r += 1
#     if(flag):
#         rem = min(rem, N-(r-l-1))

# print(N+rem)

for i in range(N):
    if(s[i:] == s[i:][::-1]):
        print(N+i)
        break