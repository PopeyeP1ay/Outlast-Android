package local.outlast.dev;
import android.app.Activity;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.WindowManager;
import android.widget.Toast;
import java.io.File;
public final class MainActivity extends Activity implements SurfaceHolder.Callback {
    static { System.loadLibrary("steam_api"); System.loadLibrary("outlast"); System.loadLibrary("outlast_dev"); }
    private static native void nativeSetSurface(Surface surface, int w, int h);
    private static native boolean nativeConfigureResolution(int w,int h);
    private static native long nativeActualRenderSize();
    private int renderW=800,renderH=600;
    private boolean fillScreen=false;
    private static native int nativeRun(String root, String log);
    private static native long nativeFrames();
    private static native void nativeCapture();
    private final Handler handler = new Handler(Looper.getMainLooper());
    private boolean started, ended;
    private static native boolean nativeTouch(int phase,int x,int y,int time);
    private int finger=-1,lastX,lastY;
    private float downX,downY,previousX,previousY,carryX,carryY;
    private boolean dragging,releasePending;
    private int now(){return (int)android.os.SystemClock.uptimeMillis();}
    private boolean inputReady(){return started&&!ended&&hasWindowFocus();}
    private final Runnable releaseTouch=new Runnable(){public void run(){
        if(!releasePending)return;
        if(ended){releasePending=false;return;}
        releasePending=!nativeTouch(2,lastX,lastY,now());
        if(releasePending)handler.postDelayed(this,32);
    }};
    private void lift(){releaseControls024();liftLook039();}
    private void liftLook039(){finger=-1;dragging=false;carryX=carryY=0;
        if(releasePending){handler.removeCallbacks(releaseTouch);releaseTouch.run();}}
    @Override public void onWindowFocusChanged(boolean focus){
        super.onWindowFocusChanged(focus);
        if(!focus)lift();
        else getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
    }
    private boolean touch(View view,android.view.MotionEvent e){
        if(!inputReady())return false;
        int op=e.getActionMasked(),idx=e.getActionIndex();
        if(op==android.view.MotionEvent.ACTION_CANCEL){liftLook039();return true;}
        if(op==android.view.MotionEvent.ACTION_DOWN){
            if(releasePending)return true;
            finger=e.getPointerId(idx);downX=previousX=e.getX(idx);downY=previousY=e.getY(idx);
            dragging=false;carryX=carryY=0;return true;
        }
        if(finger<0)return true;
        if(op==android.view.MotionEvent.ACTION_POINTER_DOWN)return true;
        if(op==android.view.MotionEvent.ACTION_POINTER_UP&&e.getPointerId(idx)!=finger)return true;
        idx=e.findPointerIndex(finger);if(idx<0){liftLook039();return true;}
        float x=e.getX(idx),y=e.getY(idx);
        if(!dragging&&Math.hypot(x-downX,y-downY)>dp(8))dragging=true;
        if(dragging&&(op==android.view.MotionEvent.ACTION_MOVE||op==android.view.MotionEvent.ACTION_UP||op==android.view.MotionEvent.ACTION_POINTER_UP)){
            carryX+=(x-previousX)*800/Math.max(1,view.getWidth());
            carryY+=(y-previousY)*600/Math.max(1,view.getHeight());
            int dx=(int)carryX,dy=(int)carryY;carryX-=dx;carryY-=dy;
            if(dx!=0||dy!=0)nativeTouch(3,dx,dy,now());
        }
        previousX=x;previousY=y;
        if(op==android.view.MotionEvent.ACTION_UP||op==android.view.MotionEvent.ACTION_POINTER_UP){
            finger=-1;
            if(!dragging&&!releasePending){
                long dim=nativeActualRenderSize();int actualW=(int)(dim>>>32),actualH=(int)dim;
                if(actualW<=0||actualH<=0){actualW=renderW;actualH=renderH;}
                lastX=Math.max(0,Math.min(actualW-1,(int)(x*actualW/Math.max(1,view.getWidth()))));
                lastY=Math.max(0,Math.min(actualH-1,(int)(y*actualH/Math.max(1,view.getHeight()))));
                if(nativeTouch(0,lastX,lastY,now())){releasePending=true;handler.postDelayed(releaseTouch,90);}
            }
            dragging=false;carryX=carryY=0;
        }return true;
    }

    @Override public void onCreate(Bundle b) {
        super.onCreate(b);
        initializeAudio029();
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
        homePage();
    }
    private android.widget.Spinner textures,shadows,effects,resolution,presentation;
    private final java.util.Map<String,android.widget.Spinner> advancedControls=new java.util.LinkedHashMap<>();
    private android.content.SharedPreferences prefs;
    private boolean playRequested;

    private final String[] scaleValues={"100.000000"};
    private android.widget.TextView line(String text,int size,int color){
        android.widget.TextView v=new android.widget.TextView(this);v.setText(text);v.setTextSize(size);v.setTextColor(color);return v;
    }
    private int dp(int n){return Math.round(n*getResources().getDisplayMetrics().density);}
    private android.widget.Spinner choice(android.widget.LinearLayout parent,String label,String[] items,int selected){
        android.widget.LinearLayout row=new android.widget.LinearLayout(this);row.setGravity(android.view.Gravity.CENTER_VERTICAL);row.setPadding(0,dp(1),0,dp(1));
        row.addView(line(label,13,0xffe0e7dd),new android.widget.LinearLayout.LayoutParams(0,dp(40),1));
        android.widget.Spinner spin=new android.widget.Spinner(this,android.widget.Spinner.MODE_DROPDOWN);
        android.widget.ArrayAdapter<String> adapter=new android.widget.ArrayAdapter<>(this,android.R.layout.simple_spinner_item,items);
        adapter.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);spin.setAdapter(adapter);spin.setBackgroundColor(0xffb6c4af);spin.setSelection(Math.max(0,Math.min(selected,items.length-1)));
        row.addView(spin,new android.widget.LinearLayout.LayoutParams(0,dp(40),1));parent.addView(row);return spin;
    }
    // Separate saved launcher choices from INI files the game rewrites during startup.
    private android.content.SharedPreferences profile(){return getSharedPreferences("launcher023",MODE_PRIVATE);}
    private String profileKey(){return gameRoot().getAbsolutePath()+"/";}
    private int choiceValue(String name,int fallback){return profile().getInt(profileKey()+name,getSharedPreferences("launcher022",MODE_PRIVATE).getInt(profileKey()+name,fallback));}
    private String savedMap(){return profile().getString(profileKey()+"profile",null);}
    private void startGame(){
        if(importing || playRequested || !validRoot(gameRoot()))return;
        try{
            int index=LauncherConfig.validMode(choiceValue("resolution",0));
            int[] dim=LauncherConfig.MODES[index];renderW=dim[0];renderH=dim[1];
            fillScreen=choiceValue("presentation",0)==1;
            String packed=savedMap();
            java.util.Map<String,String> config;
            if(packed==null){settingsPage();Toast.makeText(this,"Choose your graphics settings and Save first",Toast.LENGTH_LONG).show();return;}
            config=LauncherConfig.unpack(packed);
            if(!config.get("resx").equals("ResX="+renderW)||!config.get("resy").equals("ResY="+renderH))throw new java.io.IOException("Profile resolution mismatch");
            LauncherConfig.applyProfile(gameRoot(),config);
            if(!nativeConfigureResolution(renderW,renderH))throw new java.io.IOException("Native renderer rejected resolution");
            android.util.Log.i("Outlast022","Applied saved engine config: "+renderW+"x"+renderH+"; fill="+fillScreen);
            launchSurface();
        }catch(Exception ex){new android.app.AlertDialog.Builder(this).setTitle("Settings not applied").setMessage(ex.toString()).setPositiveButton("OK",null).show();}
    }
    private void launchSurface(){
        if(importing || playRequested || !validRoot(gameRoot()))return;
        playRequested=true;
        SurfaceView v=new SurfaceView(this);
        android.widget.FrameLayout frame=new android.widget.FrameLayout(this){
            @Override protected void onMeasure(int ws,int hs){
                int w=View.MeasureSpec.getSize(ws),h=View.MeasureSpec.getSize(hs);
                int vw=fillScreen?w:Math.min(w,(int)((long)h*renderW/renderH));
                int vh=fillScreen?h:(int)((long)vw*renderH/renderW);
                android.widget.FrameLayout.LayoutParams p=(android.widget.FrameLayout.LayoutParams)v.getLayoutParams();
                p.width=vw;p.height=vh;super.onMeasure(ws,hs);
            }};
        frame.setBackgroundColor(0xff000000);frame.addView(v,new android.widget.FrameLayout.LayoutParams(-1,-1,android.view.Gravity.CENTER));
        frame.setMotionEventSplittingEnabled(true);
        attachHud024(frame,false);setContentView(frame);v.setOnTouchListener(this::touch);v.getHolder().addCallback(this);
    }
    private File gameRoot(){
        File fallback=new File(getFilesDir(),"game");File selected=new File(getSharedPreferences("launcher346",MODE_PRIVATE).getString("gameRoot",fallback.getAbsolutePath()));return validRoot(selected)?selected:fallback;
    }
    private boolean validRoot(File root){return new File(root,"OLGame.bin").isFile() && new File(root,"OLGame.bin").canRead() && new File(root,"GameFiles/OLGame").isDirectory() && new File(root,"GameFiles/OLGame").canRead();}
    private android.widget.Button action(String text,int color){
        android.widget.Button b=new android.widget.Button(this);b.setText(text);b.setTextColor(0xffffffff);b.setAllCaps(false);b.setTextSize(13);b.setMinHeight(0);b.setMinimumHeight(0);b.setPadding(dp(8),0,dp(8),0);
        android.graphics.drawable.GradientDrawable bg=new android.graphics.drawable.GradientDrawable();bg.setColor(color);bg.setCornerRadius(dp(8));bg.setStroke(dp(1),0x70879280);b.setBackground(bg);return b;
    }
    private static final int PICK_GAME=405;
    private boolean importing;
    private void chooseFolder(){
        if(importing||playRequested)return;
        new android.app.AlertDialog.Builder(this).setTitle("Game folder")
          .setMessage("Browse for a prepared Outlast folder containing OLGame.bin and GameFiles. Or use game files installed by the PC setup tool.")
          .setPositiveButton("Browse",(d,w)->{
            android.content.Intent i=new android.content.Intent(android.content.Intent.ACTION_OPEN_DOCUMENT_TREE);
            i.addFlags(android.content.Intent.FLAG_GRANT_READ_URI_PERMISSION|android.content.Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION|android.content.Intent.FLAG_GRANT_PREFIX_URI_PERMISSION);
            try{startActivityForResult(i,PICK_GAME);}catch(android.content.ActivityNotFoundException e){Toast.makeText(this,"Android folder browser unavailable; use PC setup",Toast.LENGTH_LONG).show();}
          }).setNeutralButton("App storage",(d,w)->{getSharedPreferences("launcher346",MODE_PRIVATE).edit().remove("gameRoot").apply();homePage();})
          .setNegativeButton("Cancel",null).show();
    }
    private static final String DOC_ID=android.provider.DocumentsContract.Document.COLUMN_DOCUMENT_ID;
    private static final String DOC_NAME=android.provider.DocumentsContract.Document.COLUMN_DISPLAY_NAME;
    private static final String DOC_MIME=android.provider.DocumentsContract.Document.COLUMN_MIME_TYPE;
    private static final String DIR=android.provider.DocumentsContract.Document.MIME_TYPE_DIR;
    private static final String IMAGE_SHA="c021da636fdb8c01cd6ead371705b30e3403ebe576bb132077dfc14ab5e1adda";
    private static final class Doc {
        final String id,name,mime;
        Doc(String i,String n,String m){id=i;name=n;mime=m;}
        boolean directory(){return DIR.equals(mime);}
    }
    private java.util.List<Doc> children(android.net.Uri tree,String id)throws java.io.IOException {
        java.util.ArrayList<Doc> list=new java.util.ArrayList<>();
        android.net.Uri uri=android.provider.DocumentsContract.buildChildDocumentsUriUsingTree(tree,id);
        try(android.database.Cursor c=getContentResolver().query(uri,new String[]{DOC_ID,DOC_NAME,DOC_MIME},null,null,null)){
            if(c==null)throw new java.io.IOException("Cannot read selected folder");
            while(c.moveToNext())list.add(new Doc(c.getString(0),c.getString(1),c.getString(2)));
        }return list;
    }
    private Doc findDoc(android.net.Uri tree,String id,String name,boolean directory)throws java.io.IOException {
        for(Doc d:children(tree,id))if(name.equals(d.name)&&d.directory()==directory)return d;
        throw new java.io.IOException("Missing "+name+". Select the prepared folder, not the raw PC installation.");
    }
    private void copyDoc(android.net.Uri tree,Doc doc,File out,int depth)throws java.io.IOException {
        if(depth>40||doc.name==null||doc.name.isEmpty()||doc.name.equals(".")||doc.name.equals("..")||doc.name.contains("/")||doc.name.contains("\\")||out.exists())throw new java.io.IOException("Unsafe or duplicate document: "+doc.name);
        if(doc.directory()){
            if(!out.mkdir())throw new java.io.IOException("Cannot create "+out);
            for(Doc child:children(tree,doc.id))copyDoc(tree,child,new File(out,child.name),depth+1);
        }else{
            android.net.Uri uri=android.provider.DocumentsContract.buildDocumentUriUsingTree(tree,doc.id);
            try(java.io.InputStream in=getContentResolver().openInputStream(uri);java.io.FileOutputStream dest=new java.io.FileOutputStream(out)){
                if(in==null)throw new java.io.IOException("Cannot open "+doc.name);
                byte[] buf=new byte[262144];int n;while((n=in.read(buf))!=-1){if(n>0)dest.write(buf,0,n);}
            }
        }
    }
    private String fileHash(File f)throws Exception {
        java.security.MessageDigest md=java.security.MessageDigest.getInstance("SHA-256");
        try(java.io.InputStream in=new java.io.FileInputStream(f)){byte[] buf=new byte[262144];int n;while((n=in.read(buf))!=-1)if(n>0)md.update(buf,0,n);}
        StringBuilder hex=new StringBuilder();for(byte b:md.digest())hex.append(String.format(java.util.Locale.US,"%02x",b&255));return hex.toString();
    }
    @Override protected void onActivityResult(int request,int result,android.content.Intent data){
        super.onActivityResult(request,result,data);
        if(request!=PICK_GAME||result!=RESULT_OK||data==null||data.getData()==null||importing)return;
        final android.net.Uri tree=data.getData();
        importing=true;
        final android.app.ProgressDialog progress=new android.app.ProgressDialog(this);progress.setMessage("Importing game files. Keep Outlast open.");progress.setCancelable(false);progress.show();
        new Thread(()->{
            File target=new File(getFilesDir(),"import-"+java.util.UUID.randomUUID());
            try{
                String id=android.provider.DocumentsContract.getTreeDocumentId(tree);
                Doc image=findDoc(tree,id,"OLGame.bin",false), files=findDoc(tree,id,"GameFiles",true);
                findDoc(tree,files.id,"OLGame",true);findDoc(tree,files.id,"Engine",true);
                // Use a private POSIX directory: SAF content URIs are not native paths.
                if(!target.mkdir())throw new java.io.IOException("Cannot create import folder");
                copyDoc(tree,image,new File(target,"OLGame.bin"),0);
                if(!IMAGE_SHA.equals(fileHash(new File(target,"OLGame.bin"))))throw new java.io.IOException("Mapped executable is incompatible with this engine");
                copyDoc(tree,files,new File(target,"GameFiles"),0);
                for(String sub:new String[]{"Binaries/Win32","OutlastTemp","OutlastUser"}){
                    File f=new File(target,"GameFiles/"+sub);if(!f.isDirectory()&&!f.mkdirs())throw new java.io.IOException("Cannot create "+sub);
                }
                if(!validRoot(target))throw new java.io.IOException("Incomplete import");
                getSharedPreferences("launcher346",MODE_PRIVATE).edit().putString("gameRoot",target.getAbsolutePath()).commit();
                runOnUiThread(()->{importing=false;if(isFinishing()||isDestroyed())return;progress.dismiss();homePage();Toast.makeText(this,"Game folder imported",Toast.LENGTH_LONG).show();});
            }catch(Exception ex){
                // Only remove the uniquely named private directory created by this import.
                deleteImport(target);
                runOnUiThread(()->{importing=false;if(isFinishing()||isDestroyed())return;progress.dismiss();new android.app.AlertDialog.Builder(this).setTitle("Import failed").setMessage(ex.toString()).setPositiveButton("OK",null).show();});
            }
        },"OutlastImport").start();
    }
    private void deleteImport(File f){File[] list=f.listFiles();if(list!=null)for(File child:list)deleteImport(child);f.delete();}

    private static native boolean nativeControl024(int vk,int scan,boolean down,int time);
    private static final String[] HUD_NAMES={"MOVE","RUN","CROUCH","CAMERA","USE","JUMP","NIGHT","BATTERY","PAUSE","ZOOM IN","ZOOM OUT","LEAN LEFT","LEAN RIGHT","DOCUMENTS / NOTES"};

    private static final String[] HUD_ICONS={"","run","crouch","camera","interact","jump","nightvision","battery","pause","zoom_in","zoom_out","LeanLeft","LeanRight","TAB"};
    private final android.graphics.Bitmap[] icons039=new android.graphics.Bitmap[HUD_ICONS.length];
    private android.graphics.Bitmap icon039(int id){
        if(id==0)return null;
        if(icons039[id]!=null)return icons039[id];
        try(java.io.InputStream in=getAssets().open("hud039/"+HUD_ICONS[id]+".png")){
            android.graphics.BitmapFactory.Options o=new android.graphics.BitmapFactory.Options();o.inSampleSize=4;o.inPreferredConfig=android.graphics.Bitmap.Config.ARGB_8888;
            android.graphics.Bitmap b=android.graphics.BitmapFactory.decodeStream(in,null,o);
            if(b==null)throw new java.io.IOException("Invalid icon "+HUD_ICONS[id]);
            int w=b.getWidth(),h=b.getHeight(),l=w,t=h,r=0,d=0;
            int[] pixels=new int[w*h];b.getPixels(pixels,0,w,0,0,w,h);
            for(int y=0;y<h;y++)for(int x=0;x<w;x++)if((pixels[y*w+x]>>>24)>24){l=Math.min(l,x);t=Math.min(t,y);r=Math.max(r,x+1);d=Math.max(d,y+1);}
            if(r>l&&d>t)b=android.graphics.Bitmap.createBitmap(b,l,t,r-l,d-t);
            return icons039[id]=b;
        }catch(java.io.IOException ex){android.util.Log.e("Outlast039","HUD icon unavailable",ex);return null;}
    }

    private static final int[] VK024={87,65,83,68,160,162,2,1,32,70,82,27,256,257,81,69,9};
    private static final int[] SC024={17,30,31,32,42,29,0,0,57,33,19,1,0,0,16,18,15};
    private static final float[] HX={.15f,.88f,.88f,.91f,.75f,.75f,.91f,.62f,.50f,.74f,.74f,.34f,.48f,.34f};
    private static final float[] HY={.73f,.73f,.91f,.25f,.48f,.88f,.45f,.91f,.12f,.20f,.33f,.72f,.72f,.12f};
    private final boolean[] wanted024=new boolean[VK024.length],sent024=new boolean[VK024.length];
    private boolean retry024;
    private int zoomUp039,zoomDown039;
    private android.content.SharedPreferences hudPrefs(){return getSharedPreferences("outlast024_controls",MODE_PRIVATE);}
    private String hudKey(int id,String field){return id+"/"+field;}
    private float hudFloat(int id,String f,float def){return hudPrefs().getFloat(hudKey(id,f),def);}
    private boolean hudEnabled(int id){return hudPrefs().getBoolean(hudKey(id,"enabled"),true);}
    private float clamp024(float v,float lo,float hi){return Math.max(lo,Math.min(hi,v));}
    private final Runnable retryInput024=new Runnable(){public void run(){retry024=false;sync024();}};
    private void sync024(){
        if(ended||!started){java.util.Arrays.fill(sent024,false);return;}
        boolean pending=false;
        for(int i=0;i<VK024.length;i++)if(wanted024[i]!=sent024[i]){
            if(nativeControl024(VK024[i],SC024[i],wanted024[i],now()))sent024[i]=wanted024[i];else pending=true;
        }
        if(inputReady()){
            while(zoomUp039>0){if(!nativeControl024(256,0,true,now())){pending=true;break;}zoomUp039--;}
            while(zoomDown039>0){if(!nativeControl024(257,0,true,now())){pending=true;break;}zoomDown039--;}
        }
        if(pending&&!retry024){retry024=true;handler.postDelayed(retryInput024,32);}
    }
    private void releaseControls024(){zoomUp039=zoomDown039=0;java.util.Arrays.fill(wanted024,false);sync024();}
    private void setControl024(int id,boolean down){
        if(id==9||id==10){if(down){if(id==9)zoomUp039=Math.min(16,zoomUp039+1);else zoomDown039=Math.min(16,zoomDown039+1);sync024();}return;}
        if(id==2){if(down){wanted024[id+3]=!wanted024[id+3];sync024();}return;}
        wanted024[id+3]=down;sync024();
    }
    private void move024(float x,float y){
        wanted024[0]=y<-.25f;wanted024[1]=x<-.25f;wanted024[2]=y>.25f;wanted024[3]=x>.25f;sync024();
    }
    private class Hud024 extends View {
        final int id;final boolean edit;float px,py,size,opacity,dx,dy,ax,ay;int pointer=-1;
        boolean enabled,pressed;final android.graphics.Paint paint=new android.graphics.Paint(3);
        final android.graphics.RectF imageRect039=new android.graphics.RectF();final android.graphics.Bitmap icon;
        Hud024(int i,boolean ed){super(MainActivity.this);id=i;edit=ed;icon=icon039(i);
            px=hudFloat(i,"x",HX[i]);py=hudFloat(i,"y",HY[i]);size=hudFloat(i,"size",i==0?.40f:i>=9?.12f:.19f);opacity=hudFloat(i,"alpha",.66f);enabled=hudEnabled(i);
            setContentDescription(HUD_NAMES[i]);setVisibility(ed||enabled?View.VISIBLE:View.GONE);
        }
        void place(){if(!(getParent() instanceof android.widget.FrameLayout))return;
            android.widget.FrameLayout f=(android.widget.FrameLayout)getParent();int w=f.getWidth(),h=f.getHeight();if(w<=0||h<=0)return;
            int side=Math.max(dp(32),(int)(Math.min(w,h)*size));side=Math.min(side,Math.min(w,h));
            android.widget.FrameLayout.LayoutParams p=(android.widget.FrameLayout.LayoutParams)getLayoutParams();int left=(int)clamp024(px*w-side/2f,0,w-side),top=(int)clamp024(py*h-side/2f,0,h-side);
            if(p.width!=side||p.height!=side||p.leftMargin!=left||p.topMargin!=top){p.width=side;p.height=side;p.leftMargin=left;p.topMargin=top;setLayoutParams(p);}invalidate();
        }
        void save(){hudPrefs().edit().putFloat(hudKey(id,"x"),px).putFloat(hudKey(id,"y"),py).putFloat(hudKey(id,"size"),size).putFloat(hudKey(id,"alpha"),opacity).putBoolean(hudKey(id,"enabled"),enabled).apply();}
        @Override protected void onDraw(android.graphics.Canvas c){super.onDraw(c);float w=getWidth(),h=getHeight(),r=Math.min(w,h)/2f-2,cx=w/2,cy=h/2;
            int a=(int)(255*opacity*(enabled?1:.35f));paint.setColor(android.graphics.Color.argb(Math.max(18,a/2),14,23,18));paint.setStyle(android.graphics.Paint.Style.FILL);c.drawCircle(cx,cy,r,paint);
            paint.setStyle(android.graphics.Paint.Style.STROKE);paint.setStrokeWidth(edit&&selected024==id?dp(3):dp(1));paint.setColor(android.graphics.Color.argb(a,edit&&selected024==id?255:190,220,180));c.drawCircle(cx,cy,r,paint);paint.setStyle(android.graphics.Paint.Style.FILL);
            paint.setColor(android.graphics.Color.argb(Math.max(30,a),230,240,225));paint.setTextAlign(android.graphics.Paint.Align.CENTER);paint.setTypeface(android.graphics.Typeface.DEFAULT_BOLD);paint.setTextSize(Math.max(dp(8),Math.min(dp(13),w/(HUD_NAMES[id].length()*.7f))));
            if(id==0){c.drawText("▲",cx,cy-r*.55f,paint);c.drawText("▼",cx,cy+r*.79f,paint);c.drawText("◀",cx-r*.62f,cy+dp(4),paint);c.drawText("▶",cx+r*.62f,cy+dp(4),paint);c.drawCircle(cx+dx*r*.65f,cy+dy*r*.65f,r*.24f,paint);}
            else{
                boolean active=pressed||(!edit&&id==2&&wanted024[id+3]);
                if(active){paint.setColor(android.graphics.Color.argb(Math.min(150,a),112,151,105));c.drawCircle(cx,cy,r*.91f,paint);}
                if(icon!=null){float k=r*1.55f/Math.max(icon.getWidth(),icon.getHeight());float iw=icon.getWidth()*k,ih=icon.getHeight()*k;
                    imageRect039.set(cx-iw/2,cy-ih/2,cx+iw/2,cy+ih/2);paint.setColor(0xffffffff);paint.setAlpha(a);paint.setFilterBitmap(true);c.drawBitmap(icon,null,imageRect039,paint);paint.setAlpha(255);
                }else{paint.setColor(android.graphics.Color.argb(a,245,245,240));c.drawText(HUD_NAMES[id],cx,cy-(paint.ascent()+paint.descent())/2,paint);}
            }
        }
        @Override public boolean onTouchEvent(android.view.MotionEvent e){int op=e.getActionMasked(),idx=e.getActionIndex();
            if(op==android.view.MotionEvent.ACTION_DOWN){pointer=e.getPointerId(idx);ax=e.getRawX();ay=e.getRawY();if(edit){select024(id);return true;}if(!inputReady()){pointer=-1;return true;}pressed=true;if(id!=0)setControl024(id,true);}
            if(pointer<0)return true;
            if(op==android.view.MotionEvent.ACTION_POINTER_UP&&e.getPointerId(idx)!=pointer)return true;
            if(op==android.view.MotionEvent.ACTION_CANCEL||op==android.view.MotionEvent.ACTION_UP||op==android.view.MotionEvent.ACTION_POINTER_UP){pointer=-1;pressed=false;dx=dy=0;if(edit)save();else if(id==0)move024(0,0);else setControl024(id,false);invalidate();return true;}
            if(op==android.view.MotionEvent.ACTION_MOVE||op==android.view.MotionEvent.ACTION_DOWN){idx=e.findPointerIndex(pointer);if(idx<0){pointer=-1;pressed=false;dx=dy=0;if(!edit){if(id==0)move024(0,0);else if(id!=2)setControl024(id,false);}invalidate();return true;}
                if(edit&&op==android.view.MotionEvent.ACTION_MOVE){View f=(View)getParent();px=clamp024(px+(e.getRawX()-ax)/Math.max(1,f.getWidth()),0,1);py=clamp024(py+(e.getRawY()-ay)/Math.max(1,f.getHeight()),0,1);ax=e.getRawX();ay=e.getRawY();place();save();}
                else if(!edit&&id==0){dx=clamp024((e.getX(idx)-getWidth()/2f)/(getWidth()/2f),-1,1);dy=clamp024((e.getY(idx)-getHeight()/2f)/(getHeight()/2f),-1,1);move024(dx,dy);}invalidate();
            }return true;
        }
    }
    private Hud024[] editor024;private int selected024=0;private android.widget.SeekBar size024,alpha024;private android.widget.CheckBox enabled024;private android.widget.TextView name024;private boolean selecting024;
    private Hud024[] attachHud024(android.widget.FrameLayout frame,boolean edit){
        Hud024[] result=new Hud024[HUD_NAMES.length];
        for(int i=0;i<result.length;i++){Hud024 v=new Hud024(i,edit);result[i]=v;frame.addView(v,new android.widget.FrameLayout.LayoutParams(1,1,android.view.Gravity.TOP|android.view.Gravity.LEFT));}
        frame.setMotionEventSplittingEnabled(true);frame.addOnLayoutChangeListener((v,l,t,r,b,ol,ot,or,ob)->{for(Hud024 h:result)h.place();});frame.post(()->{for(Hud024 h:result)h.place();});return result;
    }
    private void select024(int i){selected024=i;selecting024=true;Hud024 h=editor024[i];name024.setText(HUD_NAMES[i]);size024.setProgress(Math.round(h.size*100)-10);alpha024.setProgress(Math.round(h.opacity*100)-15);enabled024.setChecked(h.enabled);selecting024=false;for(Hud024 v:editor024)v.invalidate();}
    private void controlsPage024(){if(playRequested)return;
        android.widget.LinearLayout root=new android.widget.LinearLayout(this);root.setOrientation(android.widget.LinearLayout.VERTICAL);root.setBackgroundColor(0xff101510);
        android.widget.LinearLayout bar=new android.widget.LinearLayout(this);bar.setGravity(android.view.Gravity.CENTER_VERTICAL);
        android.widget.Button back=action("Done",0xff364836);back.setOnClickListener(v->homePage());bar.addView(back,new android.widget.LinearLayout.LayoutParams(dp(70),dp(40)));
        android.widget.TextView guide=line("Drag controls • tap to resize / hide",12,0xffeeeeee);bar.addView(guide,new android.widget.LinearLayout.LayoutParams(0,dp(40),1));
        android.widget.Button reset=action("Reset layout",0xff543333);reset.setOnClickListener(v->new android.app.AlertDialog.Builder(this).setMessage("Reset only the control layout?").setPositiveButton("Reset",(d,w)->{hudPrefs().edit().clear().commit();controlsPage024();}).setNegativeButton("Cancel",null).show());bar.addView(reset,new android.widget.LinearLayout.LayoutParams(dp(110),dp(40)));root.addView(bar);
        android.widget.FrameLayout preview=new android.widget.FrameLayout(this);preview.setBackgroundColor(0xff202923);root.addView(preview,new android.widget.LinearLayout.LayoutParams(-1,0,1));editor024=attachHud024(preview,true);
        android.widget.LinearLayout opts=new android.widget.LinearLayout(this);opts.setGravity(android.view.Gravity.CENTER_VERTICAL);name024=line("MOVE",12,0xffeeeeee);opts.addView(name024,new android.widget.LinearLayout.LayoutParams(dp(64),dp(42)));
        opts.addView(line("Size",11,0xffeeeeee));size024=new android.widget.SeekBar(this);size024.setMax(45);opts.addView(size024,new android.widget.LinearLayout.LayoutParams(0,dp(42),1));opts.addView(line("Opacity",11,0xffeeeeee));alpha024=new android.widget.SeekBar(this);alpha024.setMax(85);opts.addView(alpha024,new android.widget.LinearLayout.LayoutParams(0,dp(42),1));enabled024=new android.widget.CheckBox(this);enabled024.setText("Show");enabled024.setTextColor(0xffeeeeee);opts.addView(enabled024);root.addView(opts);setContentView(root);
        android.widget.SeekBar.OnSeekBarChangeListener listener=new android.widget.SeekBar.OnSeekBarChangeListener(){public void onStartTrackingTouch(android.widget.SeekBar s){}public void onStopTrackingTouch(android.widget.SeekBar s){}public void onProgressChanged(android.widget.SeekBar s,int n,boolean user){if(selecting024||!user)return;Hud024 h=editor024[selected024];if(s==size024)h.size=(n+10)/100f;else h.opacity=(n+15)/100f;h.place();h.save();}};
        size024.setOnSeekBarChangeListener(listener);alpha024.setOnSeekBarChangeListener(listener);enabled024.setOnCheckedChangeListener((v,checked)->{if(!selecting024){Hud024 h=editor024[selected024];h.enabled=checked;h.invalidate();h.save();}});select024(0);
    }

    private void homePage(){
        android.widget.FrameLayout frame=new android.widget.FrameLayout(this);frame.setBackgroundColor(0xff101510);
        try(java.io.InputStream in=getAssets().open("outlast_launcher_background.png")){
            android.graphics.Bitmap bitmap=android.graphics.BitmapFactory.decodeStream(in);
            if(bitmap!=null){android.widget.ImageView art=new android.widget.ImageView(this);art.setImageBitmap(bitmap);art.setScaleType(android.widget.ImageView.ScaleType.CENTER_CROP);frame.addView(art,new android.widget.FrameLayout.LayoutParams(-1,-1));}
        }catch(java.io.IOException ignored){}
        View tint=new View(this);tint.setBackgroundColor(0x18000000);frame.addView(tint,new android.widget.FrameLayout.LayoutParams(-1,-1));
        android.widget.LinearLayout controls=new android.widget.LinearLayout(this);controls.setOrientation(android.widget.LinearLayout.VERTICAL);controls.setGravity(android.view.Gravity.CENTER);controls.setPadding(dp(8),dp(5),dp(8),dp(6));controls.setBackgroundColor(0x70101510);
        android.widget.FrameLayout.LayoutParams pos=new android.widget.FrameLayout.LayoutParams(Math.min(dp(300),getResources().getDisplayMetrics().widthPixels-dp(24)),-2,android.view.Gravity.BOTTOM|android.view.Gravity.CENTER_HORIZONTAL);pos.setMargins(dp(8),dp(4),dp(8),dp(8));frame.addView(controls,pos);
        android.widget.TextView title=line("OUTLAST",24,0xffe6eddf);title.setGravity(android.view.Gravity.CENTER);title.setTypeface(android.graphics.Typeface.DEFAULT_BOLD);controls.addView(title);
        android.widget.TextView status=line("ARM64  |  Vulkan / DXVK  |  "+(savedMap()==null?"Choose settings":LauncherConfig.MODE_NAMES[LauncherConfig.validMode(choiceValue("resolution",0))]),10,0xffb8c9b2);status.setGravity(android.view.Gravity.CENTER);controls.addView(status);
        android.widget.TextView folder=line((validRoot(gameRoot())?"Game files ready":"Game files missing"),11,0xffd0d8cc);folder.setGravity(android.view.Gravity.CENTER);controls.addView(folder);
        android.widget.Button pick=action("Browse Game Folder",0xc0263329);pick.setOnClickListener(v->chooseFolder());controls.addView(pick,new android.widget.LinearLayout.LayoutParams(-1,dp(36)));
        android.widget.Button play=action("PLAY",0xd08e2828);play.setOnClickListener(v->{if(validRoot(gameRoot()))startGame();else chooseFolder();});android.widget.LinearLayout.LayoutParams pp=new android.widget.LinearLayout.LayoutParams(-1,dp(44));pp.topMargin=dp(4);controls.addView(play,pp);
        android.widget.LinearLayout bottom=new android.widget.LinearLayout(this);bottom.setGravity(android.view.Gravity.CENTER_VERTICAL);android.widget.Button settings=action("Settings",0xc0263329);settings.setOnClickListener(v->settingsPage());bottom.addView(settings,new android.widget.LinearLayout.LayoutParams(0,dp(36),1));
        android.widget.Button hud=action("Controls",0xc0263329);hud.setOnClickListener(v->controlsPage024());bottom.addView(hud,new android.widget.LinearLayout.LayoutParams(0,dp(36),1));
        android.widget.Button youtube=action("▶",0xffb91c1c);youtube.setContentDescription("PopeyeP1ay YouTube channel");youtube.setOnClickListener(v->{try{startActivity(new android.content.Intent(android.content.Intent.ACTION_VIEW,android.net.Uri.parse("https://www.youtube.com/@PopeyeP1ay")));}catch(android.content.ActivityNotFoundException ex){Toast.makeText(this,"No browser available",Toast.LENGTH_SHORT).show();}});android.widget.LinearLayout.LayoutParams yp=new android.widget.LinearLayout.LayoutParams(dp(40),dp(36));yp.leftMargin=dp(8);bottom.addView(youtube,yp);controls.addView(bottom,new android.widget.LinearLayout.LayoutParams(-1,-2));
        android.widget.ScrollView sc=new android.widget.ScrollView(this);sc.setFillViewport(false);frame.removeView(controls);sc.addView(controls);frame.addView(sc,pos);
        setContentView(frame);
    }
    private void settingsPage(){
        prefs=getSharedPreferences("launcher346",MODE_PRIVATE);
        android.widget.ScrollView scroll=new android.widget.ScrollView(this);scroll.setFillViewport(true);scroll.setBackgroundColor(0xff101610);
        android.widget.LinearLayout panel=new android.widget.LinearLayout(this);panel.setOrientation(android.widget.LinearLayout.VERTICAL);panel.setPadding(dp(14),dp(8),dp(14),dp(8));scroll.addView(panel);
        panel.addView(line("OUTLAST",22,0xffc3d9b2));panel.addView(line("POPEYEPLAY  /  ARM64  /  Settings",12,0xff96aa92));
        try{java.util.Map<String,String> actual=LauncherConfig.actual(gameRoot());
            panel.addView(line(LauncherConfig.summary(gameRoot()),12,0xffb5c1b2));
            textures=choice(panel,"Textures",LauncherConfig.QUALITY,LauncherConfig.validQuality(choiceValue("textures",LauncherConfig.actualQuality(actual,"T"))));
            shadows=choice(panel,"Shadows",LauncherConfig.QUALITY,LauncherConfig.validQuality(choiceValue("shadows",LauncherConfig.actualQuality(actual,"S"))));
            effects=choice(panel,"Effects",LauncherConfig.QUALITY,LauncherConfig.validQuality(choiceValue("effects",LauncherConfig.actualQuality(actual,"E"))));
            resolution=choice(panel,"Render resolution",LauncherConfig.MODE_NAMES,LauncherConfig.validMode(choiceValue("resolution",LauncherConfig.actualMode(actual))));
            presentation=choice(panel,"Screen scaling",new String[]{"Fit aspect ratio","Fill display (stretch)"},choiceValue("presentation",0));
            panel.addView(line("Advanced graphics  /  original UE3 INI options",15,0xffc3d9b2));
            panel.addView(line("Choose individual overrides or leave them at preset values. Engine support and visual effect still need verification.",12,0xffb5c1b2));
            android.widget.LinearLayout advancedPanel=new android.widget.LinearLayout(this);advancedPanel.setOrientation(android.widget.LinearLayout.VERTICAL);
            advancedControls.clear();
            for(String[] row:LauncherConfig.ADVANCED){
                String[] items=LauncherConfig.advancedChoices(row);String key=row[0].toLowerCase(java.util.Locale.ROOT);
                String saved=profile().getString(profileKey()+"advanced/"+key,items[0]);
                int sel=java.util.Arrays.asList(items).indexOf(saved);
                android.widget.Spinner spinner=choice(advancedPanel,row[1],items,Math.max(0,sel));advancedControls.put(key,spinner);
            }
            android.widget.Button expand=action("Show all advanced graphics settings ("+advancedControls.size()+")",0xff263329);
            advancedPanel.setVisibility(View.GONE);expand.setOnClickListener(v->{boolean show=advancedPanel.getVisibility()!=View.VISIBLE;advancedPanel.setVisibility(show?View.VISIBLE:View.GONE);expand.setText(show?"Hide advanced graphics settings":"Show all advanced graphics settings ("+advancedControls.size()+")");});
            panel.addView(expand,new android.widget.LinearLayout.LayoutParams(-1,dp(40)));panel.addView(advancedPanel);
        }catch(Exception ex){
            panel.addView(line("Could not read game settings: "+ex.getMessage(),12,0xffff9999));
            android.widget.Button back=action("Back",0xff263329);
            back.setOnClickListener(v->homePage());panel.addView(back);setContentView(scroll);return;
        }
        panel.addView(line("Save applies YOUR profile to desktop graphics buckets so automatic quality selection cannot simply restore stock values from those buckets. The in-game quality label may not match a custom profile. No preset is forced. Restart to change resolution. Audio not available.",13,0xffb5c1b2));
        android.widget.Button reset=action("Discard unsaved changes",0xff263329);reset.setOnClickListener(v->settingsPage());panel.addView(reset,new android.widget.LinearLayout.LayoutParams(-1,dp(40)));
        android.widget.Button play=action("Save settings",0xff8e2828);play.setOnClickListener(v->{
            if(playRequested)return;
            int t=textures.getSelectedItemPosition(),s=shadows.getSelectedItemPosition(),e=effects.getSelectedItemPosition();
            play.setEnabled(false);
            try{
                int r=resolution.getSelectedItemPosition(),p=presentation.getSelectedItemPosition();
                java.util.Map<String,String> values=LauncherConfig.snapshot(gameRoot(),t,s,e,r);
                String k=profileKey();
                android.content.SharedPreferences.Editor saved=profile().edit();
                for(String[] row:LauncherConfig.ADVANCED){
                    String key=row[0].toLowerCase(java.util.Locale.ROOT);android.widget.Spinner control=advancedControls.get(key);
                    int pos=control.getSelectedItemPosition();LauncherConfig.applyAdvanced(values,row,pos);
                    saved.putString(k+"advanced/"+key,LauncherConfig.advancedChoices(row)[pos]);
                }
                LauncherConfig.applyProfile(gameRoot(),values);
                if(!saved.putInt(k+"textures",t).putInt(k+"shadows",s).putInt(k+"effects",e)
                    .putInt(k+"resolution",r).putInt(k+"presentation",p).putString(k+"profile",LauncherConfig.pack(values)).commit())throw new java.io.IOException("Could not persist launcher profile");
                Toast.makeText(this,"Profile saved; actual runtime values must be checked after Play",Toast.LENGTH_SHORT).show();settingsPage();
            }
            catch(Exception ex){android.util.Log.e("Launcher346","Config apply failed",ex);new android.app.AlertDialog.Builder(this).setTitle("Settings not applied").setMessage(ex.toString()).setPositiveButton("OK",null).show();play.setEnabled(true);}
        });panel.addView(play,new android.widget.LinearLayout.LayoutParams(-1,dp(40)));
        android.widget.Button unchanged=action("Back to launcher",0xff263329);unchanged.setOnClickListener(v->homePage());panel.addView(unchanged,new android.widget.LinearLayout.LayoutParams(-1,dp(40)));
        setContentView(scroll);
    }

    private static native boolean nativeMenuKey(int vk,int scan,boolean extended,
                                                    boolean up,boolean repeat,int time);
    @Override public boolean dispatchKeyEvent(android.view.KeyEvent event) {
        int action=event.getAction();
        if (!started || ended || !hasWindowFocus() || !event.hasNoModifiers() ||
            (action!=android.view.KeyEvent.ACTION_DOWN && action!=android.view.KeyEvent.ACTION_UP))
            return super.dispatchKeyEvent(event);
        int vk,scan;
        switch(event.getKeyCode()) {
        case android.view.KeyEvent.KEYCODE_W: vk=87;scan=17;break;
        case android.view.KeyEvent.KEYCODE_S: vk=83;scan=31;break;
        case android.view.KeyEvent.KEYCODE_A: vk=65;scan=30;break;
        case android.view.KeyEvent.KEYCODE_D: vk=68;scan=32;break;
        case android.view.KeyEvent.KEYCODE_E: vk=69;scan=18;break;
        case android.view.KeyEvent.KEYCODE_DPAD_LEFT: vk=37;scan=0x4b;break;
        case android.view.KeyEvent.KEYCODE_DPAD_UP: vk=38;scan=0x48;break;
        case android.view.KeyEvent.KEYCODE_DPAD_RIGHT: vk=39;scan=0x4d;break;
        case android.view.KeyEvent.KEYCODE_DPAD_DOWN: vk=40;scan=0x50;break;
        case android.view.KeyEvent.KEYCODE_DPAD_CENTER:
        case android.view.KeyEvent.KEYCODE_ENTER: vk=13;scan=0x1c;break;
        case android.view.KeyEvent.KEYCODE_BACK:
        case android.view.KeyEvent.KEYCODE_ESCAPE: vk=27;scan=1;break;
        default: return super.dispatchKeyEvent(event);
        }
        return nativeMenuKey(vk,scan,vk>=37&&vk<=40,action==android.view.KeyEvent.ACTION_UP,
                             event.getRepeatCount()!=0,(int)event.getEventTime()) || super.dispatchKeyEvent(event);
    }
    @Override public void surfaceCreated(SurfaceHolder h) { }
    @Override public void surfaceChanged(SurfaceHolder h,int format,int w,int height) {
        if(!playRequested)return;
        nativeSetSurface(h.getSurface(),w,height);
        if(started)return;
        File root=gameRoot();
        String session=getIntent().getStringExtra("session");
        if(session==null || !session.matches("[0-9a-f]{16}")) { session=java.util.UUID.randomUUID().toString().replace("-", "").substring(0,16); }
        if(!new File(root,"OLGame.bin").isFile() || !new File(root,"GameFiles/OLGame").isDirectory()) { Toast.makeText(this,"Verified game files are not staged",Toast.LENGTH_LONG).show(); return; }
        final String log=new File(getFilesDir(),"run-"+session+".log").getAbsolutePath();
        started=true;
        new Thread(() -> {
            int rc=nativeRun(root.getAbsolutePath(),log);
            runOnUiThread(() -> { ended=true; lift(); Toast.makeText(this,"Original engine returned "+rc+". See terminal log.",Toast.LENGTH_LONG).show(); });
        },"OutlastEngine").start();
        
    }
    @Override public void surfaceDestroyed(SurfaceHolder h) { releaseControls024();nativeSetSurface(null,0,0); }
    @Override protected void onPause(){lift();super.onPause();}
    @Override protected void onDestroy() { lift();handler.removeCallbacks(releaseTouch); super.onDestroy(); if(started&&!ended) android.os.Process.killProcess(android.os.Process.myPid()); }

    private static native boolean nativeAudio029Init();
    private void initializeAudio029(){
        String result;
        try {
            System.loadLibrary("SDL3");
            System.loadLibrary("FAudio");
            Class<?> s=Class.forName("org.libsdl.app.SDL");
            try { s.getMethod("setupJNI",int.class).invoke(null,16); }
            catch(NoSuchMethodException e){ s.getMethod("setupJNI").invoke(null); }
            s.getMethod("initialize").invoke(null);
            boolean contextSet=false;
            for(java.lang.reflect.Method method:s.getMethods()){
                if(method.getName().equals("setContext") && method.getParameterTypes().length==1 && method.getParameterTypes()[0].isInstance(this)){
                    method.invoke(null,this); contextSet=true; break;
                }
            }
            if(!contextSet)throw new IllegalStateException("SDL context API unavailable");
            Object ctx=Class.forName("org.libsdl.app.SDLActivity").getMethod("getContext").invoke(null);
            if(ctx!=this)throw new IllegalStateException("SDL Activity context not bound to game");
            result=nativeAudio029Init()?"PASS SDL hardware audio initialized":"FAIL native SDL audio initialization";
        }catch(Exception|LinkageError e){result="FAIL "+e.toString();}
        android.util.Log.i("Outlast029",result);
        try(java.io.FileOutputStream out=new java.io.FileOutputStream(new java.io.File(getFilesDir(),"audio029-init.log"),false)){
            out.write((result+"\n").getBytes(java.nio.charset.StandardCharsets.UTF_8));out.getFD().sync();
        }catch(java.io.IOException e){android.util.Log.e("Outlast029","Audio init log",e);}
    }
}
