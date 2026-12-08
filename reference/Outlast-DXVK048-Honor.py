"""Package verified DXVK048 native payload using the physical Honor launcher."""
import hashlib, json, os, re, shutil, subprocess, sys, tempfile, zipfile
from pathlib import Path
ROOT=Path('E:/New folder (2)/OutlastAndroid')
WORK=ROOT/'DXVK048'
BASE=ROOT/'DXVK043-HUD/Outlast-DXVK043-HUD.apk'
TEST=WORK/'Outlast-DXVK048-BlueStacks.apk'
OUT=WORK/'Outlast-DXVK048-Honor.apk'
REPLACE={'lib/arm64-v8a/liboutlast.so','lib/arm64-v8a/libFAudio.so'}
def need(ok,msg):
    if not ok: raise RuntimeError(msg)
def digest(f):
    h=hashlib.sha256()
    for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()
def sha(p):
    with p.open('rb') as f:return digest(f)
def members(z):
    names=[i.filename for i in z.infolist() if not i.filename.startswith('META-INF/') and not i.is_dir()]
    need(len(names)==len(set(names)),'Duplicate ZIP member')
    result={}
    for n in names:
        with z.open(n) as f:result[n]=digest(f)
    return result
def run(*args):subprocess.run(list(map(str,args)),check=True)
def main():
    need(os.name=='nt','Run with Windows Python')
    need(not OUT.exists(),'Honor APK already exists; preserving it')
    a=json.loads((BASE.parent/'apk-build.json').read_text());b=json.loads((WORK/'apk-build.json').read_text())
    need(sha(BASE)==a['apk_sha256'] and sha(TEST)==b['apk_sha256'],'APK checkpoint hash mismatch')
    need(b['guest_functions']==145246 and len(b['optimized_sites'])==54 if isinstance(b['optimized_sites'],list) else b['guest_functions']==145246 and b['optimized_sites']==54,'Unexpected DXVK048 inventory')
    tmp=WORK/'tmp';tmp.mkdir(exist_ok=True)
    for k in ('TEMP','TMP','TMPDIR'):os.environ[k]=str(tmp)
    sdk=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk';bt=sdk/'build-tools/35.0.0'
    java=shutil.which('java') or 'C:/Program Files/Eclipse Adoptium/jdk-17.0.21.9-hotspot/bin/java.exe'
    sign=[java,'-Djava.io.tmpdir='+str(tmp),'-jar',bt/'lib/apksigner.jar']
    def cert(p):
        text=subprocess.check_output(list(map(str,[*sign,'verify','--print-certs',p])),text=True)
        c=re.findall(r'Signer #\d+ certificate SHA-256 digest: ([a-fA-F0-9]+)',text)
        need(bool(c),'Cannot verify signing identity: '+str(p));return sorted(c)
    identity=cert(BASE);need(cert(TEST)==identity,'Signing identities differ')
    with zipfile.ZipFile(BASE) as base,zipfile.ZipFile(TEST) as test:
        old=members(base);new=members(test)
        need(REPLACE<=old.keys() and REPLACE<=new.keys(),'Native library missing')
        need(new['lib/arm64-v8a/liboutlast.so']==b['apk_engine_sha256'],'Engine mismatch')
        need(new['lib/arm64-v8a/libFAudio.so']==sha(ROOT/'DXVK047/libFAudio.so'),'FAudio mismatch')
        native=lambda d:{k:v for k,v in d.items() if k.startswith('lib/') and k not in REPLACE}
        need(native(old)==native(new),'Other native libraries differ; refusing unsafe combination')
        expected=dict(old);expected.update({k:new[k] for k in REPLACE})
        with tempfile.TemporaryDirectory(dir=tmp) as t:
            t=Path(t);unsigned=t/'unsigned.apk';aligned=t/'aligned.apk';signed=t/'signed.apk'
            with zipfile.ZipFile(unsigned,'w') as z:
                for i in base.infolist():
                    if i.filename.startswith('META-INF/'):continue
                    src=test if i.filename in REPLACE else base
                    with src.open(i.filename) as f,z.open(i,'w') as g:shutil.copyfileobj(f,g)
            run(bt/'zipalign.exe','-p','-f','4',unsigned,aligned)
            run(*sign,'sign','--ks',ROOT/'Build/DevAPK/debug.keystore','--ks-key-alias','outlastdev','--ks-pass','env:OUTLAST_KS_PASS','--key-pass','env:OUTLAST_KEY_PASS','--v4-signing-enabled','false','--out',signed,aligned)
            need(cert(signed)==identity,'Honor APK signing identity changed')
            with zipfile.ZipFile(signed) as z:need(members(z)==expected,'Unexpected package changes')
            signed.replace(OUT)
    report=dict(b);report.update(apk_sha256=sha(OUT),launcher_parent_sha256=sha(BASE),native_parent_sha256=sha(TEST),test_target='Honor X6c',physical_test='not_run')
    (WORK/'honor-apk-build.json').write_text(json.dumps(report,indent=2))
    print('[PASS] Honor launcher and HUD preserved; only engine and FAudio replaced:',OUT,flush=True)
if __name__=='__main__':
    try:main()
    except Exception as e:print('[STOP]',e,flush=True);sys.exit(1)
