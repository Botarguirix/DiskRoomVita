"""Vuelca todos los scripts en texto legible, de una vez (solo para leer; work/ no va a git): todo_gml.py data.win SALIDA [interna|...]"""
import sys,os,io,contextlib,types
AQ=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,AQ)
import gmleg
src=open(AQ+'/gmdis.py',encoding='utf8').read(); cab,cola=src.split("if __name__=='__main__':",1)
G={'__name__':'dis'}; datos,sal=sys.argv[1],sys.argv[2]; exec(cab,G)
blq='if True:'+cola.replace("sys.argv[2]=='--ini'","False"); cod=compile(blq,'dis','exec'); todo=G['lista']; ents=todo('CODE')
class R: pass
with open(sal,'w',encoding='utf8') as f:
    for e in ents:
        n=G['S'](G['u'](e)); G['lista']=lambda k,e=e:[e]
        def corre(*a,**k):
            b=io.StringIO(); v=sys.argv; sys.argv=['x',datos,n,'20000']
            with contextlib.redirect_stdout(b): exec(cod,G)
            sys.argv=v; r=R(); r.stdout=b.getvalue(); return r
        gmleg.subprocess=types.SimpleNamespace(run=corre)
        try: f.write('===== '+n+'\n'+'\n'.join(gmleg.lee(n))+'\n')
        except Exception as x: f.write('===== '+n+'\n   // no se pudo: '+repr(x)+'\n')
print(len(ents),'scripts; variables internas:'); print(' '.join(sorted({v[0] for v in G['V'] if v[2]==-6})))
