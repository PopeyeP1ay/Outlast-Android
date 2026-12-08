#!/usr/bin/env python3
"""DXVK049: verified, isolated -O2 hot guest TU experiment. No DSP replacement."""
import hashlib, json, os, re, shutil, subprocess, sys, tempfile, zipfile, importlib.util
from pathlib import Path
sys.dont_write_bytecode=True
CANDIDATES={
 'tu_00213': ['d16523f87b6e0792faf73175b9b8d5ec045b1ba3ced5b6d401651f7d19848cf9'],
 'tu_0021b': ['a379715df272671d8f84d1ad046b97c1039de859e162707494421f6db3ae8fa8'],
 'tu_00220': ['f2ade0fa8388f2c30943fb37df7ce69d29f21f0f2a43eea6505dc2bb321e9779'],
 'tu_00222': ['d21d2c7611f70b285091b9457d385f69b162a49d1372d30230b075665964c35e'],
}
# Additional candidate from the supplied archive (full hash filled below).
CANDIDATES['tu_0021b'].append('d07a464086d780a5f07379b1f1380dc36d864d89394e6aa9e4883ac931c08d3c')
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
    root=Path('/mnt/e/New folder (2)/OutlastAndroid');old=root/'DXVK048';work=root/'DXVK049';tmpenv(work);os.chdir(root)
    receipt=work/'compile-receipt.json';receipt.unlink(missing_ok=True)
    bin=Path.home()/'toolchains/ativ-android/ndk/toolchains/llvm/prebuilt/linux-x86_64/bin';clang=bin/'clang';copy=bin/'llvm-objcopy';nm=bin/'llvm-nm'
    ver=capture(clang,'--version');need(REV in ver and 'clang version 21.0.0' in ver,'Original Clang 21 revision missing')
    rt=root/'Tools/Impulse-FONV/recomp/rt.h';need(sha(rt)==RT_SHA,'Runtime header changed')
    p48=json.loads((old/'wsl-compile-receipt.json').read_text());p48src=old/'NEON/tu_00222.c';p48obj=old/'NEON/tu_00222.o'
    need(sha(p48src)==p48['patched_source_sha256'] and sha(p48obj)==p48['optimized_object_sha256'],'DXVK048 NEON checkpoint changed')
    flags=['--target=aarch64-linux-android24','-std=gnu11','-fPIC','-fno-strict-aliasing','-fwrapv','-I'+str(rt.parent)]
    def strip(p,out):run(copy,'--strip-debug',p,out);return sha(out)
    results=[];skipped=[]
    for tu,hashes in CANDIDATES.items():
        d=work/tu;d.mkdir(exist_ok=True);orig=root/'Build/Stage7/objects'/f'{tu}.o';parent=p48obj if tu=='tu_00222' else orig
        basehash=strip(orig,d/'original.stripped.o');matched=None
        for h in hashes:
            candidate=old/'Candidates'/f'{h[:12]}-{tu}.c'
            if not candidate.is_file() or sha(candidate)!=h:continue
            baseline=d/f'{tu}.c';shutil.copyfile(candidate,baseline);obj=d/'baseline.o'
            print('[BASELINE]',tu,h[:12],flush=True);run(clang,*flags,'-O1','-c',baseline,'-o',obj)
            if strip(obj,d/'baseline.stripped.o')==basehash:matched=candidate;break
        if matched is None:
            skipped.append(tu);print('[SKIP] No exact baseline match:',tu,flush=True);continue
        source=p48src if tu=='tu_00222' else matched
        shutil.copyfile(source,d/f'{tu}.c');out=d/'optimized.o'
        run(clang,*flags,'-O2','-c',d/f'{tu}.c','-o',out)
        need(symbols(nm,out)==symbols(nm,parent),'Global symbol inventory changed: '+tu)
        if tu=='tu_00222':
            dis=capture(bin/'llvm-objdump','-d','--disassemble-symbols=g_1116f60,g_11176b0',out)
            counts={i:len(re.findall(r'\b'+i+r'\s+v\d+\.2d\b',dis,re.I)) for i in ('fadd','fsub','fmul')}
            need(all(counts.values()),'DXVK048 packed arithmetic missing after -O2');print('[NEON]',counts,flush=True)
        results.append({'tu':tu,'source_sha256':sha(source),'parent_sha256':sha(parent),'original_sha256':sha(orig),'optimized_sha256':sha(out)})
        print('[PASS]',tu,'exact original baseline; O2 built',flush=True)
    need(results,'No verified objects; no APK changed')
    receipt.write_text(json.dumps({'compiler':ver,'flags':flags,'optimization':'-O2','objects':results,'skipped':skipped},indent=2));print('[PASS] WSL receipt:',receipt,flush=True)

def package_windows():
    root=Path('E:/New folder (2)/OutlastAndroid');project=Path('E:/OutlastNativeVulkan');old=root/'DXVK048';work=root/'DXVK049';tmp=tmpenv(work);os.chdir(root)
    parent=old/'Outlast-DXVK048-Honor.apk';out=work/'Outlast-DXVK049-Honor.apk';engine=work/'liboutlast.so';need(not out.exists(),'DXVK049 APK already exists; preserving it')
    oldreport=json.loads((old/'honor-apk-build.json').read_text());need(sha(parent)==oldreport['apk_sha256'] and sha(old/'liboutlast.so')==oldreport['apk_engine_sha256'] and oldreport['guest_functions']==145246,'DXVK048 checkpoint mismatch')
    receipt=json.loads((work/'compile-receipt.json').read_text());need(REV in receipt['compiler'] and receipt['objects'],'Missing verified WSL objects')
    m=load(project/'Outlast-DXVK017-MassRecovery.py');b=m.load('Outlast-BuildTrace315');ndk=b.t.NDK;sdk=b.sdk;nm=ndk/'llvm-nm.exe';copy=ndk/'llvm-objcopy.exe'
    objects=[Path(x.strip().strip('"')) for x in (old/'objects.rsp').read_text().splitlines() if x.strip()];need(all(p.is_file() for p in objects),'Link inputs missing')
    for r in receipt['objects']:
        tu=r['tu'];need(tu in CANDIDATES,'Unexpected TU');d=work/tu;orig=root/'Build/Stage7/objects'/f'{tu}.o';previous=old/'NEON/tu_00222.o' if tu=='tu_00222' else orig;new=d/'optimized.o'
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
    report=dict(oldreport);report.update(apk_sha256=sha(out),apk_engine_sha256=sha(engine),parent_apk_sha256=sha(parent),optimized_tus=receipt['objects'],skipped_tus=receipt['skipped'],physical_test='not_run',test_target='Honor X6c',cmsis_integrated=False)
    (work/'honor-apk-build.json').write_text(json.dumps(report,indent=2));print('[PASS] Signed Honor APK:',out,flush=True)

if __name__=='__main__':
    try:
        if sys.argv[1:]==['--wsl-compile'] and os.name!='nt':compile_wsl()
        elif sys.argv[1:]==[] and os.name=='nt':package_windows()
        else:raise RuntimeError('Use WSL --wsl-compile, then Windows Python with no arguments')
    except Exception as e:print('[STOP]',e,flush=True);sys.exit(1)
