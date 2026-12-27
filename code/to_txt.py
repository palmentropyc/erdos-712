"""JSON certificate -> plain text for verify2.   usage: to_txt.py cert.json cert.txt"""
import sys, json
c=json.load(open(sys.argv[1]))
with open(sys.argv[2],'w') as f:
    f.write(f"{c['r']} {c['k']} {c['colours']}\n{' '.join(c['p'])}\n{len(c['bit_prob'])}\n"+''.join(f"{a} {b} {s}\n" for a,b,s in c['bit_prob']))
    f.write(f"{len(c['selected'])}\n"+''.join(' '.join(map(str,a))+' '+s+'\n' for a,s in c['selected']))
