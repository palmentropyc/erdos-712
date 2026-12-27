import os
os.makedirs('specs',exist_ok=True)
def w(name,C,P,q,ordered=0,pc=None,inv=None):
    with open('specs/'+name,'w') as f:
        f.write(f"C {C}\nP {P}\nordered {ordered}\npc {' '.join(map(str,pc or [1/C]*C))}\n")
        if inv: f.write("inv "+' '.join(map(str,inv))+"\n")
        f.write("q\n")
        for a in range(C):
            for b in range(a,C): f.write(f"{a} {b} "+' '.join(map(str,q(a,b)))+"\n")
        f.write("-1\n")
bip=lambda a,b:[1,0] if a==b else [.5,.5]
full=lambda a,b:[.5,.5]
if __name__=='__main__':
    w('c1full',1,2,full); w('c2bip',2,2,bip); w('c2full',2,2,full); w('c3bip',3,2,bip); w('c4bip',4,2,bip); w('c3full',3,2,full)
    w('c1_3',1,3,lambda a,b:[1/3]*3)
    w('tour',1,2,full,inv=[1,0]); w('tour2',2,2,full,inv=[1,0])
    w('c4z',4,2,lambda a,b:[.5,.5] if a//2!=b//2 else [1,0])   # 2 sides x latent bit
    w('o_c2bip',2,2,bip,1); w('o_c2full',2,2,full,1); w('o_c3bip',3,2,bip,1); w('o_c1full',1,2,full,1); w('o_c3',3,1,lambda a,b:[1],1); w('o_c4',4,1,lambda a,b:[1],1); w('o_c5',5,1,lambda a,b:[1],1); w('o_c6',6,1,lambda a,b:[1],1)
    w('o_c4z',4,2,lambda a,b:[.5,.5] if a//2!=b//2 else [1,0],1); w('c4zf',4,2,full)
    for C in range(3,9): w(f'c{C}',C,1,lambda a,b:[1])
    w('c2dir',2,2,bip,inv=[1,0]); w('c3dir',3,2,bip,inv=[1,0])
    w('c4full',4,2,full)
    for C in range(9,21): w(f'c{C}',C,1,lambda a,b:[1])
    for C in (4,6,8,10,12,16): w(f'c{C}p',C,2,lambda a,b:[.5,.5] if a//2==b//2 and a!=b else [1,0])
    for C in range(3,11): w(f'c{C}in',C,2,lambda a,b:[.5,.5] if a==b else [1,0])
