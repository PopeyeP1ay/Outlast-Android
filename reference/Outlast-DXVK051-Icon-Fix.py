"""Add or replace an explicit launcher icon without rebuilding DEX or native code."""
import hashlib, io, json, os, re, shutil, struct, subprocess, sys, tempfile, zipfile
from pathlib import Path
from PIL import Image, ImageOps
ROOT=Path('E:/New folder (2)/OutlastAndroid'); BASE=ROOT/'DXVK050/Outlast-DXVK050-Honor.apk'
WORK=ROOT/'DXVK051'; OUT=WORK/'Outlast-DXVK051-Honor.apk'; ICON=Path('E:/Downloads/Outlasticon.png')
U=lambda b,o=0:struct.unpack_from('<I',b,o)[0]
H=lambda b,o=0:struct.unpack_from('<H',b,o)[0]
P=lambda *v:struct.pack('<'+'I'*len(v),*v)
NONE=0xffffffff
ANDROID='http://schemas.android.com/apk/res/android'; ICON_ATTR=0x01010002

def need(x,m):
    if not x:raise RuntimeError(m)
def digest(f):
    h=hashlib.sha256()
    for b in iter(lambda:f.read(1048576),b''):h.update(b)
    return h.hexdigest()
def sha(p):
    with open(p,'rb') as f:return digest(f)
def sig(n):return bool(re.fullmatch(r'META-INF/(?:MANIFEST\.MF|[^/]+\.(?:SF|RSA|DSA|EC))',n,re.I))
def inventory(z):
    d={}
    for i in z.infolist():
        if i.is_dir() or sig(i.filename):continue
        need(i.filename not in d,'Duplicate ZIP entry '+i.filename)
        with z.open(i) as f:d[i.filename]=digest(f)
    return d
def run(*a):subprocess.run(list(map(str,a)),check=True)
def capture(*a):return subprocess.check_output(list(map(str,a)),text=True,encoding='utf-8',errors='replace',stderr=subprocess.STDOUT)
def chunks(b,start):
    p=start
    while p<len(b):
        need(p+8<=len(b),'Truncated XML chunk'); n=U(b,p+4);need(n>=H(b,p+2)>=8 and p+n<=len(b),'Invalid XML chunk')
        yield b[p:p+n];p+=n
    need(p==len(b),'XML size mismatch')
def length8(b,p):
    v=b[p];return (((v&127)<<8)|b[p+1],p+2) if v&128 else (v,p+1)
def length16(b,p):
    v=H(b,p);return (((v&32767)<<16)|H(b,p+2),p+4) if v&32768 else (v,p+2)
def strings(c):
    count,styles,flags,start,style_start=struct.unpack_from('<5I',c,8); hs=H(c,2)
    need(hs>=28 and hs+4*(count+styles)<=start<=len(c),'Invalid string pool')
    out=[]
    for i in range(count):
        p=start+U(c,hs+4*i)
        if flags&256:
            _,p=length8(c,p);n,p=length8(c,p);out.append(c[p:p+n].decode('utf-8'))
        else:
            n,p=length16(c,p);out.append(c[p:p+2*n].decode('utf-16-le'))
    return out

def add_icon_manifest(b,resource_id):
    need(H(b)==3 and H(b,2)==8 and U(b,4)==len(b),'Unexpected binary manifest format')
    cc=list(chunks(b,8)); need(cc and H(cc[0])==1,'Missing string pool')
    pool=cc[0]; ss=strings(pool);need(ANDROID in ss,'Missing Android namespace');ns=ss.index(ANDROID)
    mi=next((i for i,c in enumerate(cc) if H(c)==0x180),None)
    if mi is None:cc.insert(1,struct.pack('<HHI',0x180,8,8));mi=1
    rm=cc[mi];need(H(rm,2)==8 and (len(rm)-8)%4==0,'Unexpected resource map');ids=[U(rm,i) for i in range(8,len(rm),4)]
    idx=next((i for i,s in enumerate(ss) if s=='icon' and i<len(ids) and ids[i]==ICON_ATTR),None)
    if idx is None:
        # Append string; existing string indices, styles and offsets stay unchanged.
        count,styles,flags,start,style_start=struct.unpack_from('<5I',pool,8);hs=H(pool,2);idx=count
        end=style_start or len(pool);raw=pool[start:end];old_offsets=pool[hs:hs+4*count];style_offsets=pool[hs+4*count:hs+4*(count+styles)]
        new=b'\x04\x04icon\0' if flags&256 else b'\x04\x00i\x00c\x00o\x00n\x00\x00\x00'
        off=len(raw);raw+=new;raw+=b'\0'*((-len(raw))%4)
        pre=old_offsets+P(off)+style_offsets+pool[hs+4*(count+styles):start]
        newstart=hs+len(pre);tail=pool[style_start:] if style_start else b''
        hdr=bytearray(pool[:hs]);struct.pack_into('<I',hdr,4,newstart+len(raw)+len(tail));struct.pack_into('<5I',hdr,8,count+1,styles,flags&~1,newstart,newstart+len(raw) if style_start else 0)
        cc[0]=bytes(hdr)+pre+raw+tail;ss.append('icon')
        ids.extend([0]*max(0,idx+1-len(ids)));ids[idx]=ICON_ATTR
        cc[mi]=struct.pack('<HHI',0x180,8,8+4*len(ids))+P(*ids)
    found=0
    for i,c in enumerate(cc):
        if H(c)!=0x102:continue
        hs=H(c,2);need(hs==16 and len(c)>=36,'Unexpected start element')
        name=ss[U(c,20)]
        if name!='application':continue
        found+=1;ast,asz,num=struct.unpack_from('<3H',c,24);base=16+ast
        need(asz==20 and base>=36 and base+num*asz<=len(c),'Unexpected attribute layout')
        attrs=[c[base+j*20:base+(j+1)*20] for j in range(num)]
        attr=P(ns,idx,NONE)+struct.pack('<HBBI',8,0,1,resource_id)
        matching=[j for j,a in enumerate(attrs) if U(a)==ns and ss[U(a,4)]=='icon']
        need(len(matching)<=1,'Duplicate application icon')
        if matching:attrs[matching[0]]=attr;pos=None
        else:
            # Keep Android resource attributes in resource-id order; keep existing relative order.
            def rid(a):
                k=U(a,4);return ids[k] if k<len(ids) else 0
            pos=next((j for j,a in enumerate(attrs) if rid(a)>ICON_ATTR),len(attrs));attrs.insert(pos,attr)
        head=bytearray(c[:base]);struct.pack_into('<I',head,4,len(c)+(20 if pos is not None else 0));struct.pack_into('<H',head,28,len(attrs))
        if pos is not None:
            for o in (30,32,34):
                v=H(head,o)
                if v and v>pos:struct.pack_into('<H',head,o,v+1)
        cc[i]=bytes(head)+b''.join(attrs)+c[base+num*20:]
    need(found==1,'Expected exactly one application element')
    body=b''.join(cc);return struct.pack('<HHI',3,8,8+len(body))+body

def icon_image(src,w,h):
    im=ImageOps.contain(src,(w,h),Image.Resampling.LANCZOS);canvas=Image.new('RGBA',(w,h));canvas.paste(im,((w-im.width)//2,(h-im.height)//2));return canvas

def resource_ids(text):
    return dict((name,int(rid,16)) for rid,name in re.findall(r'\bresource\s+(0x[0-9a-fA-F]+)\s+([^\s]+)',text))
def resource_blocks(text):
    out={}; key=None
    for line in text.splitlines():
        m=re.match(r'\s*resource\s+(0x[0-9a-fA-F]+)\s+(\S+)',line)
        if m:key=m[1];out[key]=[line.strip()]
        elif re.match(r'\s*(?:type|package|Package)\b',line):key=None
        elif key and line.strip():out[key].append(line.strip())
    return out

def main():
    need(os.name=='nt','Run with Windows Python');need(BASE.is_file() and ICON.is_file(),'Missing parent APK or Outlasticon.png');need(not OUT.exists(),'Output exists; preserving it')
    report=json.loads((BASE.parent/'honor-apk-build.json').read_text());need(sha(BASE)==report['apk_sha256'] and report['guest_functions']==145246,'Parent checkpoint mismatch')
    WORK.mkdir(exist_ok=True);tmp=WORK/'tmp';tmp.mkdir(exist_ok=True)
    for k in ('TEMP','TMP','TMPDIR'):os.environ[k]=str(tmp)
    sdk=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk';bt=sdk/'build-tools/35.0.0';aapt=bt/'aapt.exe';aapt2=bt/'aapt2.exe'
    java=shutil.which('java') or 'C:/Program Files/Eclipse Adoptium/jdk-17.0.21.9-hotspot/bin/java.exe';sign=[java,'-Djava.io.tmpdir='+str(tmp),'-jar',bt/'lib/apksigner.jar']
    def cert(p):
        c=re.findall(r'Signer #\d+ certificate SHA-256 digest: ([a-fA-F0-9]+)',capture(*sign,'verify','--print-certs',p));need(c,'Missing signing certificate');return sorted(c)
    identity=cert(BASE);badging=capture(aapt,'dump','badging',BASE);xml=capture(aapt,'dump','xmltree',BASE,'AndroidManifest.xml');need("package: name='local.outlast.dev'" in badging,'Wrong package')
    with Image.open(ICON) as im:src=im.convert('RGBA')
    with zipfile.ZipFile(BASE) as z, tempfile.TemporaryDirectory(dir=tmp) as t:
        t=Path(t);old=inventory(z);need(old['lib/arm64-v8a/liboutlast.so']==report['apk_engine_sha256'],'Engine hash mismatch')
        resources=capture(aapt2,'dump','resources',BASE) if 'resources.arsc' in old else ''
        (WORK/'manifest-icon-check.txt').write_text(badging+'\n'+xml+'\n'+resources+'\n'+ '\n'.join(n for n in old if n.startswith('res/')),encoding='utf-8')
        existing_res=[n for n in old if n.startswith('res/')]
        paths=set(re.findall(r"^application-icon-\d+:'([^']+)'",badging,re.M))
        for line in badging.splitlines():
            if line.startswith(('application:','launchable-activity:')):paths.update(x for x in re.findall(r"\bicon='([^']+)'",line))
        patches={}
        if paths and all(n in old and n.lower().endswith('.png') and not n.lower().endswith('.9.png') for n in paths):
            for n in sorted(paths):
                with Image.open(io.BytesIO(z.read(n))) as im:w,h=im.size
                b=io.BytesIO();icon_image(src,w,h).save(b,format='PNG');patches[n]=b.getvalue()
        else:
            # Do not replace any nonempty existing Android resource table with an unrelated one.
            # If it contains resources, use an existing local apktool to preserve IDs.
            has_entries=bool(re.search(r'\bresource\s+0x[0-9a-fA-F]+',resources)) or bool(existing_res)
            if not has_entries:
                res=t/'res';res.mkdir();
                for density,size in [('mdpi',48),('hdpi',72),('xhdpi',96),('xxhdpi',144),('xxxhdpi',192)]:
                    d=res/('mipmap-'+density);d.mkdir();icon_image(src,size,size).save(d/'outlast_launcher.png')
                manifest=t/'AndroidManifest.xml';manifest.write_text('<manifest xmlns:android="http://schemas.android.com/apk/res/android" package="local.outlast.dev"><application android:icon="@mipmap/outlast_launcher"/></manifest>',encoding='utf-8')
                compiled=t/'compiled.zip';resource_apk=t/'icon-res.apk';run(aapt2,'compile','--dir',res,'-o',compiled);run(aapt2,'link','-I',sdk/'platforms/android-35/android.jar','--manifest',manifest,'-o',resource_apk,compiled)
                m=capture(aapt,'dump','xmltree',resource_apk,'AndroidManifest.xml');match=re.search(r'android:icon\([^)]*\)=@0x([0-9a-fA-F]+)',m);need(match,'New icon resource ID not found');rid=int(match[1],16)
                patches['AndroidManifest.xml']=add_icon_manifest(z.read('AndroidManifest.xml'),rid)
                with zipfile.ZipFile(resource_apk) as r:
                    for n in r.namelist():
                        if n=='resources.arsc' or (n.startswith('res/') and not n.endswith('/')):patches[n]=r.read(n)
            else:
                candidates=[]
                for folder in [Path('E:/Downloads'),Path('E:/Metro2033Android'),ROOT/'Tools']:
                    if folder.is_dir():candidates.extend(folder.glob('apktool*.jar'));candidates.extend(folder.glob('*/apktool*.jar'));candidates.extend(folder.glob('*/*/apktool*.jar'))
                need(candidates,'Existing resource table requires apktool. Put your existing apktool JAR in E:/Downloads and rerun. Manifest report saved.')
                apktool=[java,'-Djava.io.tmpdir='+str(tmp),'-jar',sorted(candidates)[-1]];framework=WORK/'framework';framework.mkdir(exist_ok=True)
                shell=t/'resource-shell.apk';decoded=t/'decoded';rebuilt=t/'rebuilt.apk'
                with zipfile.ZipFile(shell,'w') as s:
                    for n in old:
                        if n in ('AndroidManifest.xml','resources.arsc') or n.startswith('res/'):s.writestr(z.getinfo(n),z.read(n))
                run(*apktool,'d','-f','-s','-p',framework,'-o',decoded,shell)
                # Add unique resource name, keep all previously declared public IDs.
                for density,size in [('mdpi',48),('hdpi',72),('xhdpi',96),('xxhdpi',144),('xxxhdpi',192)]:
                    d=decoded/'res'/('mipmap-'+density);d.mkdir(parents=True,exist_ok=True);need(not (d/'popeye_outlast_launcher.png').exists(),'Icon resource already exists');icon_image(src,size,size).save(d/'popeye_outlast_launcher.png')
                mf=decoded/'AndroidManifest.xml';text=mf.read_text(encoding='utf-8');text,n=re.subn(r'(<application\b[^>]*?)(\s*/?>)',lambda m:re.sub(r'\s+android:icon="[^"]*"','',m[1])+' android:icon="@mipmap/popeye_outlast_launcher"'+m[2],text,count=1,flags=re.S);need(n==1,'Cannot edit decoded application manifest');mf.write_text(text,encoding='utf-8')
                run(*apktool,'b','-p',framework,'-o',rebuilt,decoded)
                new_res=capture(aapt2,'dump','resources',rebuilt);before=resource_ids(resources);after=resource_ids(new_res);need(before and all(after.get(k)==v for k,v in before.items()),'Existing resource IDs not preserved');oldblocks=resource_blocks(resources);newblocks=resource_blocks(new_res);need(oldblocks and all(newblocks.get(k)==v for k,v in oldblocks.items()),'Existing resource values changed; refusing rebuild')
                m=capture(aapt,'dump','xmltree',rebuilt,'AndroidManifest.xml');match=re.search(r'android:icon\([^)]*\)=@0x([0-9a-fA-F]+)',m);need(match,'Rebuilt icon ID missing')
                patches['AndroidManifest.xml']=add_icon_manifest(z.read('AndroidManifest.xml'),int(match[1],16))
                with zipfile.ZipFile(rebuilt) as r:
                    # Keep original compiled resource files byte-identical; only accept rebuilt table if paths stay available.
                    newfiles={n for n in r.namelist() if n.startswith('res/') and not n.endswith('/')};need(set(existing_res)<=newfiles,'Resource file paths changed during rebuild')
                    patches['resources.arsc']=r.read('resources.arsc')
                    for n in sorted(newfiles-set(existing_res)):patches[n]=r.read(n)
        need(patches,'No icon changes');expected=dict(old);expected.update({n:hashlib.sha256(b).hexdigest() for n,b in patches.items()})
        unsigned,aligned,signed=[t/x for x in ('unsigned.apk','aligned.apk','signed.apk')]
        with zipfile.ZipFile(unsigned,'w') as dest:
            for i in z.infolist():
                if sig(i.filename):continue
                if i.filename in patches:
                    dest.writestr(i,patches[i.filename],compress_type=zipfile.ZIP_STORED if i.filename=='resources.arsc' else i.compress_type);continue
                with z.open(i) as f,dest.open(i,'w') as g:shutil.copyfileobj(f,g)
            for n in patches.keys()-old.keys():dest.writestr(n,patches[n],compress_type=zipfile.ZIP_STORED)
        run(bt/'zipalign.exe','-p','-f','4',unsigned,aligned);run(*sign,'sign','--ks',ROOT/'Build/DevAPK/debug.keystore','--ks-key-alias','outlastdev','--ks-pass','env:OUTLAST_KS_PASS','--key-pass','env:OUTLAST_KEY_PASS','--v4-signing-enabled','false','--out',signed,aligned)
        need(cert(signed)==identity,'Signing identity changed');new_badging=capture(aapt,'dump','badging',signed)
        visible=set(re.findall(r"^application-icon-\d+:'([^']+)'",new_badging,re.M));need(visible and visible<=patches.keys(),'New icon not resolved by Android metadata')
        oldactivity=next((l.split(' label=')[0] for l in badging.splitlines() if l.startswith('launchable-activity:')),None);newactivity=next((l.split(' label=')[0] for l in new_badging.splitlines() if l.startswith('launchable-activity:')),None);need(oldactivity==newactivity and "package: name='local.outlast.dev'" in new_badging,'Launcher activity or package changed')
        with zipfile.ZipFile(signed) as s:need(inventory(s)==expected,'Unexpected APK payload change')
        (WORK/'new-icon-badging.txt').write_text(new_badging,encoding='utf-8');signed.replace(OUT)
    report.update(apk_sha256=sha(OUT),parent_apk_sha256=sha(BASE),icon_sha256=sha(ICON),icon_resources=sorted(visible),physical_test='not_run');(WORK/'honor-apk-build.json').write_text(json.dumps(report,indent=2));print('[PASS] Launcher icon verified; original engine, DEX and assets unchanged:',OUT,flush=True)
if __name__=='__main__':
    try:main()
    except Exception as e:print('[STOP]',e,flush=True);sys.exit(1)
