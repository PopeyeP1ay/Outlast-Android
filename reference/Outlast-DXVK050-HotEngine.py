#!/usr/bin/env python3
"""DXVK050: profile-ranked -O2 guest TU rebuild; preserves DXVK049. No asset changes."""
import hashlib, json, os, re, shutil, subprocess, sys, tempfile, zipfile, importlib.util
from pathlib import Path
sys.dont_write_bytecode=True
CANDIDATES={'tu_0021f': 788, 'tu_0016a': 81, 'tu_0021c': 72, 'tu_001df': 71, 'tu_0017a': 69, 'tu_00223': 65, 'tu_001fa': 57, 'tu_00178': 54, 'tu_0017c': 51, 'tu_0017e': 50, 'tu_000e2': 50, 'tu_00218': 48, 'tu_0009e': 46, 'tu_00181': 45, 'tu_00116': 38, 'tu_00159': 36, 'tu_00114': 35, 'tu_000e0': 34, 'tu_0012d': 34, 'tu_00080': 34, 'tu_00162': 32, 'tu_00180': 31, 'tu_000ed': 29, 'tu_00081': 29}
RT_SHA='1b049e91209b1099d3d81cb3058f35722aa760d8054279f2f91274c9cbc27fc3'
REV='9f872551d3c681d06fd303b36f16ed5c274735eb'
def need(x,msg):
    if not x: raise RuntimeError(msg)
def sha(p):
    h=hashlib.sha256()
    with Path(p).open('rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()
def run(*args):
    a=list(map(str,args)); print('>',subprocess.list2cmdline(a),flush=True);subprocess.run(a,check=True)
def capture(*args):return subprocess.check_output(list(map(str,args)),text=True,errors='replace',stderr=subprocess.STDOUT)
def load(p):
    s=importlib.util.spec_from_file_location(p.stem,p);m=importlib.util.module_from_spec(s);s.loader.exec_module(m);return m
def symbols(nm,p):
    return {x.split()[-1]:x.split()[-2] for x in capture(nm,'--defined-only','--extern-only',p).splitlines() if len(x.split())>=3}
def tmpenv(work):
    tmp=work/'tmp';tmp.mkdir(parents=True,exist_ok=True)
    for k in ('TEMP','TMP','TMPDIR'):os.environ[k]=str(tmp)
    return tmp

def compile_wsl():
    root=Path('/mnt/e/New folder (2)/OutlastAndroid');old=root/'DXVK049';work=root/'DXVK050';tmpenv(work);os.chdir(root)
    need(not (work/'Outlast-DXVK050-Honor.apk').exists(),'DXVK050 APK already exists; preserving it')
    receipt=work/'compile-receipt.json';receipt.unlink(missing_ok=True)
    need(shutil.disk_usage(work).free >= 3*1024**3,'Need 3 GiB free on E:')
    bin=Path.home()/'toolchains/ativ-android/ndk/toolchains/llvm/prebuilt/linux-x86_64/bin';clang=bin/'clang';copy=bin/'llvm-objcopy';nm=bin/'llvm-nm'
    ver=capture(clang,'--version');need(REV in ver and 'clang version 21.0.0' in ver,'Original Clang 21 revision missing')
    rt=root/'Tools/Impulse-FONV/recomp/rt.h';need(sha(rt)==RT_SHA,'Runtime header changed')
    p49=json.loads((old/'honor-apk-build.json').read_text());need(sha(old/'liboutlast.so')==p49['apk_engine_sha256'],'DXVK049 engine changed')
    rsp=(old/'objects.rsp').read_text().splitlines()
    active={x.strip().strip('"').replace('\\','/').casefold() for x in rsp if x.strip()}
    flags=['--target=aarch64-linux-android24','-std=gnu11','-fPIC','-fno-strict-aliasing','-fwrapv','-I'+str(rt.parent)]
    roots=[root/'Engine/Generated/UE3_SIMD',root/'Engine/Generated/UE3_CRT',root/'Engine/Generated']+[root/f'Build/Stage{i}' for i in range(7,18)]
    candidates={tu:[] for tu in CANDIDATES}
    seen=set()
    for folder in roots:
        if not folder.is_dir():continue
        for p in folder.rglob('tu_*.c'):
            if p.stem in candidates and p not in seen:
                candidates[p.stem].append(p);seen.add(p)
    def strip(p,out):run(copy,'--strip-debug',p,out);return sha(out)
    results=[];skipped=[]
    for tu,weight in CANDIDATES.items():
        d=work/tu;d.mkdir(exist_ok=True);orig=root/'Build/Stage7/objects'/f'{tu}.o'
        win='e:/'+orig.relative_to('/mnt/e').as_posix().casefold()
        if win not in active or not orig.is_file():
            skipped.append(tu);print('[SKIP] Not active Stage7:',tu,flush=True);continue
        basehash=strip(orig,d/'original.stripped.o');matched=None;hashes=set()
        for candidate in candidates[tu]:
            h=sha(candidate)
            if h in hashes:continue
            hashes.add(h);source=d/f'{tu}.c';shutil.copyfile(candidate,source);obj=d/'baseline.o'
            print('[BASELINE]',tu,weight,candidate,flush=True)
            try:run(clang,*flags,'-O1','-c',source,'-o',obj)
            except subprocess.CalledProcessError:continue
            if strip(obj,d/'baseline.stripped.o')==basehash:matched=candidate;break
        if matched is None:
            skipped.append(tu);print('[SKIP] No exact baseline match:',tu,flush=True);continue
        out=d/'optimized.o'
        try:run(clang,*flags,'-O2','-c',source,'-o',out)
        except subprocess.CalledProcessError:
            skipped.append(tu);print('[SKIP] O2 compile failed:',tu,flush=True);continue
        if symbols(nm,out)!=symbols(nm,orig):
            skipped.append(tu);print('[SKIP] Symbol mismatch:',tu,flush=True);continue
        results.append({'tu':tu,'source_sha256':sha(source),'parent_sha256':sha(orig),'original_sha256':sha(orig),'optimized_sha256':sha(out),'sample_weight':weight})
        print('[PASS]',tu,'exact original baseline; O2 built',flush=True)
    need(results,'No verified objects; no APK changed')
    receipt.write_text(json.dumps({'compiler':ver,'flags':flags,'optimization':'-O2','objects':results,'skipped':skipped},indent=2));print('[PASS] WSL receipt:',receipt,'optimized',len(results),'skipped',len(skipped),flush=True)

def package_windows():
    root=Path('E:/New folder (2)/OutlastAndroid');project=Path('E:/OutlastNativeVulkan');old=root/'DXVK049';work=root/'DXVK050';tmp=tmpenv(work);os.chdir(root)
    parent=old/'Outlast-DXVK049-Honor.apk';out=work/'Outlast-DXVK050-Honor.apk';engine=work/'liboutlast.so';need(not out.exists(),'DXVK050 APK already exists; preserving it')
    oldreport=json.loads((old/'honor-apk-build.json').read_text());need(sha(parent)==oldreport['apk_sha256'] and sha(old/'liboutlast.so')==oldreport['apk_engine_sha256'] and oldreport['guest_functions']==145246,'DXVK049 checkpoint mismatch')
    receipt=json.loads((work/'compile-receipt.json').read_text());need(REV in receipt['compiler'] and receipt['objects'],'Missing verified WSL objects')
    m=load(project/'Outlast-DXVK017-MassRecovery.py');b=m.load('Outlast-BuildTrace315');ndk=b.t.NDK;sdk=b.sdk;nm=ndk/'llvm-nm.exe';copy=ndk/'llvm-objcopy.exe'
    objects=[Path(x.strip().strip('"')) for x in (old/'objects.rsp').read_text().splitlines() if x.strip()];need(all(p.is_file() for p in objects),'Link inputs missing')
    for r in oldreport['optimized_tus']:
        p=old/r['tu']/'optimized.o';need(objects.count(p)==1 and sha(p)==r['optimized_sha256'],'Previous optimized object mismatch: '+r['tu'])
    for r in receipt['objects']:
        tu=r['tu'];need(tu in CANDIDATES,'Unexpected TU');d=work/tu;orig=root/'Build/Stage7/objects'/f'{tu}.o';previous=orig;new=d/'optimized.o'
        need(objects.count(previous)==1,'Unexpected active object owner: '+tu)
        need(sha(previous)==r['parent_sha256'] and sha(orig)==r['original_sha256'] and sha(new)==r['optimized_sha256'] and sha(d/f'{tu}.c')==r['source_sha256'],'Object receipt mismatch: '+tu)
        run(copy,'--strip-debug',orig,d/'win-original.o');run(copy,'--strip-debug',d/'baseline.o',d/'win-baseline.o')
        need(sha(d/'win-original.o')==sha(d/'win-baseline.o'),'Independent baseline verification failed: '+tu)
        need(symbols(nm,new)==symbols(nm,previous),'Global exports changed: '+tu);objects[objects.index(previous)]=new
    rsp=work/'objects.rsp';rsp.write_text(''.join(f'"{p.resolve().as_posix()}"\n' for p in objects))
    prefix=project/'Build/NativeAudio/arm64-install';vendor=root/'DXVK037/vendor';codec=root/'DXVK037';codecs=sorted((vendor/'ogg/src').glob('*.c'))+sorted((vendor/'vorbis/lib').glob('*.c'));codec_objects=[codec/('codec-vorbis-lookup.o' if x.name=='lookup.c' else x.stem+'.o') for x in codecs]
    libs=[prefix/'lib/libSDL3.so',root/'DXVK047/libFAudio.so'];need(codecs and all(x.is_file() for x in codec_objects+libs),'Codec/audio inputs missing')
    need(sha(m.DXVK)=='c44f93c7b72200277e98cdb4fd28424247abd4fe65985680ba1f6ffb8ece34e0','Vulkan library changed')
    wraps=('outlast21_lookup','fprintf','rt_import_call','g_4c8ed0','g_109c4c0','glCompileShader','glLinkProgram','glGetShaderiv','glGetProgramiv','android_texture_rgba','eglSwapBuffers','__android_log_print')+m.load('Outlast-Recovery340').EXTRA_WRAPS
    linkflags='-Wl,--no-undefined,-Bsymbolic-functions,'+','.join('--wrap='+x for x in wraps)+',-z,max-page-size=16384,-soname,liboutlast.so'
    run(ndk/'clang++.exe','--driver-mode=g++','--target=aarch64-linux-android24','-shared','-fuse-ld=lld','-static-libstdc++','-Wl,--exclude-libs,libc++_static.a:libc++abi.a',linkflags,'@'+str(rsp),b.h.srgb.BASE/'lib/libsteam_api.so',m.DXVK,*libs,*codec_objects,'-landroid','-llog','-lm','-ldl','-lEGL','-lGLESv3','-o',engine)
    before=b.b.guest_inventory(nm,old/'liboutlast.so');after=b.b.guest_inventory(nm,engine);need(before==after and len(after[0])==145246,'Guest inventory changed')
    startup=m.load('Outlast-Startup339');need(startup.read_table(engine,nm)==startup.read_table(old/'liboutlast.so',nm),'Dispatch table changed')
    need(b.b.symbol_names(nm,old/'liboutlast.so','-D','--defined-only')==b.b.symbol_names(nm,engine,'-D','--defined-only'),'Dynamic exports changed')
    print('[PASS] All 145246 guest entries retained',flush=True)
    h=load(Path(__file__).with_name('Outlast-DXVK048-Honor.py'));bt=sdk/'build-tools/35.0.0';java=shutil.which('java') or 'C:/Program Files/Eclipse Adoptium/jdk-17.0.21.9-hotspot/bin/java.exe';sign=[java,'-Djava.io.tmpdir='+str(tmp),'-jar',bt/'lib/apksigner.jar']
    def cert(p):
        c=re.findall(r'Signer #\d+ certificate SHA-256 digest: ([a-fA-F0-9]+)',capture(*sign,'verify','--print-certs',p));need(c,'Signer missing');return sorted(c)
    identity=cert(parent);entry='lib/arm64-v8a/liboutlast.so'
    with zipfile.ZipFile(parent) as z:expected=h.members(z)
    need(expected[entry]==oldreport['apk_engine_sha256'] and expected['lib/arm64-v8a/libFAudio.so']==sha(libs[1]),'Parent payload mismatch')
    with tempfile.TemporaryDirectory(dir=tmp) as t:
        t=Path(t);unsigned,aligned,signed=[t/x for x in ('unsigned.apk','aligned.apk','signed.apk')]
        with zipfile.ZipFile(parent) as z,zipfile.ZipFile(unsigned,'w') as dest:
            for info in z.infolist():
                if info.filename.startswith('META-INF/'):continue
                if info.filename==entry:dest.write(engine,info.filename,compress_type=info.compress_type);continue
                with z.open(info) as f,dest.open(info,'w') as g:shutil.copyfileobj(f,g)
        run(bt/'zipalign.exe','-p','-f','4',unsigned,aligned);run(*sign,'sign','--ks',root/'Build/DevAPK/debug.keystore','--ks-key-alias','outlastdev','--ks-pass','env:OUTLAST_KS_PASS','--key-pass','env:OUTLAST_KEY_PASS','--v4-signing-enabled','false','--out',signed,aligned)
        need(cert(signed)==identity,'Signer changed');expected[entry]=sha(engine)
        with zipfile.ZipFile(signed) as z:need(h.members(z)==expected,'Unexpected APK changes')
        signed.replace(out)
    report=dict(oldreport);report.update(apk_sha256=sha(out),apk_engine_sha256=sha(engine),parent_apk_sha256=sha(parent),previous_optimized_tus=oldreport.get('optimized_tus',[]),optimized_tus=receipt['objects'],skipped_tus=receipt['skipped'],physical_test='not_run',test_target='Honor X6c',cmsis_integrated=False)
    (work/'honor-apk-build.json').write_text(json.dumps(report,indent=2));print('[PASS] Signed Honor APK:',out,flush=True)

if __name__=='__main__':
    try:
        if sys.argv[1:]==['--wsl-compile'] and os.name!='nt':compile_wsl()
        elif sys.argv[1:]==[] and os.name=='nt':package_windows()
        else:raise RuntimeError('Use WSL --wsl-compile, then Windows Python with no arguments')
    except Exception as e:print('[STOP]',e,flush=True);sys.exit(1)
