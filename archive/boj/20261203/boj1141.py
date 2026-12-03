import sys
input = lambda: sys.stdin.readline().rstrip()

class Dsu:
    def __init__(self, N):
        self.N = N+1
        self.p = list(range(N))

    def find(self, x):
        if(x == self.p[x]):
            return x
        else :
            self.p[x] = self.find(self.p[x])
            return self.p[x]

    def merge(self, x, y):
        x = self.find(x)
        y = self.find(y)

        self.p[x] = y

N = int(input())
dsu = Dsu(N)

# s = list()
# for i in range(N):
#     s.append(input())
s = [input() for _ in range(N)]

for i in range(N):
    for j in range(N):
        if(i == j): continue

        a_idx = dsu.find(i)
        prfx_idx = dsu.find(j)

        a = s[a_idx]
        prefix = s[prfx_idx]

        if(len(prefix) > len(a)):
            a, prefix = prefix, a
            a_idx, prfx_idx = prfx_idx, a_idx

        # if(a[:len(prefix)] == prefix):
        if a.startswith(prefix):
            dsu.merge(prfx_idx, a_idx)

ans = len({dsu.find(i) for i in range(N)})
print(ans)

# vst = [False] * N

# for i in range(N):
#     vst[dsu.find(i)] = True

# ans = 0
# for i in range(N):
#     if(vst[i]): ans += 1
