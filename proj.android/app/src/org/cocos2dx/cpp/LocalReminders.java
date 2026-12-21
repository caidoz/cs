package org.cocos2dx.cpp;

import android.Manifest;
import android.app.*;
import android.content.*;
import android.content.pm.PackageManager;
import android.os.Build;

/** Local, opt-in reminders only. No remote messaging service or reward grants. */
public final class LocalReminders extends BroadcastReceiver {
    private static final String CHANNEL="game_reminders", PREFS="local_reminders";
    private static final int[] IDS={501,502,503};
    private static boolean own(int id){return id==501||id==502||id==503;}
    static boolean allowed(Context c){
        return (Build.VERSION.SDK_INT<33||c.checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS)==PackageManager.PERMISSION_GRANTED)
            && c.getSystemService(NotificationManager.class).areNotificationsEnabled();
    }
    private static PendingIntent alarm(Context c,int id){
        Intent i=new Intent(c,LocalReminders.class).setAction("kr.bigpixel.cs.REMINDER").putExtra("id",id);
        return PendingIntent.getBroadcast(c,id,i,PendingIntent.FLAG_UPDATE_CURRENT|PendingIntent.FLAG_IMMUTABLE);
    }
    private static void arm(Context c,int id,long due){
        c.getSystemService(AlarmManager.class).setAndAllowWhileIdle(AlarmManager.RTC_WAKEUP,due,alarm(c,id));
    }
    static synchronized void schedule(Context c,String title,String body,int seconds,int id){
        if(!own(id)||seconds<=0||seconds>604800||!allowed(c)||title==null||body==null)return;
        long due=System.currentTimeMillis()+seconds*1000L;
        // Persist before scheduling so a reboot/package update can restore the same reminder.
        if(c.getSharedPreferences(PREFS,0).edit().putLong(id+".due",due).putString(id+".title",title).putString(id+".body",body).commit())arm(c,id,due);
    }
    static synchronized void cancel(Context c){
        SharedPreferences.Editor edit=c.getSharedPreferences(PREFS,0).edit();
        for(int id:IDS){c.getSystemService(AlarmManager.class).cancel(alarm(c,id));c.getSystemService(NotificationManager.class).cancel(id);
            edit.remove(id+".due").remove(id+".title").remove(id+".body");}
        edit.commit();
    }
    @Override public void onReceive(Context c,Intent intent){
        synchronized(LocalReminders.class){
            SharedPreferences p=c.getSharedPreferences(PREFS,0);
            if(Intent.ACTION_BOOT_COMPLETED.equals(intent.getAction())||Intent.ACTION_MY_PACKAGE_REPLACED.equals(intent.getAction())){
                if(!allowed(c)){cancel(c);return;}
                for(int id:IDS){long due=p.getLong(id+".due",0);if(due>0)arm(c,id,Math.max(System.currentTimeMillis()+1000,due));}return;
            }
            int id=intent.getIntExtra("id",0);if(!own(id))return;
            long due=p.getLong(id+".due",0),now=System.currentTimeMillis();
            if(due<=0)return;
            if(due>now){arm(c,id,due);return;}
            String title=p.getString(id+".title",""),body=p.getString(id+".body","");
            if(!p.edit().remove(id+".due").remove(id+".title").remove(id+".body").commit())return;
            if(!allowed(c)||now-due>86400000L)return;
            NotificationManager nm=c.getSystemService(NotificationManager.class);
            if(Build.VERSION.SDK_INT>=26)nm.createNotificationChannel(new NotificationChannel(CHANNEL,title,NotificationManager.IMPORTANCE_DEFAULT));
            Intent open=new Intent(c,AppActivity.class).addFlags(Intent.FLAG_ACTIVITY_CLEAR_TOP|Intent.FLAG_ACTIVITY_SINGLE_TOP);
            PendingIntent content=PendingIntent.getActivity(c,id,open,PendingIntent.FLAG_UPDATE_CURRENT|PendingIntent.FLAG_IMMUTABLE);
            Notification.Builder n=Build.VERSION.SDK_INT>=26?new Notification.Builder(c,CHANNEL):new Notification.Builder(c);
            n.setSmallIcon(kr.bigpixel.cs.R.drawable.ic_notification).setContentTitle(title).setContentText(body)
                .setStyle(new Notification.BigTextStyle().bigText(body)).setContentIntent(content).setAutoCancel(true);
            if(Build.VERSION.SDK_INT<26)n.setDefaults(Notification.DEFAULT_SOUND);
            try{nm.notify(id,n.build());}catch(SecurityException ignored){/* Permission revoked after the check. */}
        }
    }
}
