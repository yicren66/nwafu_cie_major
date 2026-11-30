package com.example.myapplication;

import android.annotation.SuppressLint;
import android.app.Service;
import android.content.Intent;
import android.os.IBinder;
import android.util.Log;

import androidx.annotation.Nullable;

import java.security.Provider;

public class timeService extends Service {

    private Thread workThread;
    private int pointy = 0;


    @Nullable
    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }

    @SuppressLint("SuspiciousIndentation")
    public void onCreate(){
        super.onCreate();
        if (workThread == null)
        workThread = new Thread(backgroundWork,"WorkThread");
    }

    @Override
    public void onDestroy() {
        super.onDestroy();
        if(workThread.isAlive())
            workThread.interrupt();
    }

    public void onStart(Intent intent,int startId){
        super.onStart(intent,startId);
        if (!workThread.isAlive())
            workThread.start();
    }


    private Runnable backgroundWork = new Runnable() {
        @Override
        public void run() {
            try{
                while(!Thread.interrupted()) {
                    Thread.sleep(1000);
                    pointy++;
                    Log.d("TimeService", "pointy: " + pointy);
                    MainActivity.UpdateGUI(pointy);
                }
            }catch (InterruptedException e){
                e.printStackTrace();
            }

        }
    };
}
