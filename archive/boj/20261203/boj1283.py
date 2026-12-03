import sys
input = lambda: sys.stdin.readline().rstrip()

N = int(input())
cmds = [input() for _ in range(N)]

chk = set()

for cmd in cmds:
    flag = False
    cmd_list = cmd.split()

    for i, word in enumerate(cmd_list):
        if word[0].lower() in chk: continue

        flag = True
        chk.add(word[0].lower())
        cmd_list[i] = '['+word[0]+']' + word[1:]
        break
    else:
        for i, word in enumerate(cmd_list):
            for j, char in enumerate(word):
                if char.lower() in chk: continue

                flag = True
                chk.add(char.lower())
                cmd_list[i] = word[:j] + '['+char+']' + word[j+1:]
                break
            else: continue
            break

    print(' '.join(cmd_list))


            
    
        



