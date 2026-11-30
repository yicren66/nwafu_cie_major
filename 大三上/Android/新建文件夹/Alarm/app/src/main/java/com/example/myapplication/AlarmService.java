package com.example.myapplication;

import android.app.Service;
import android.content.Intent;
import android.os.Handler;
import android.os.IBinder;
import android.os.Message;
import android.os.Messenger;
import android.os.RemoteException;

import androidx.annotation.Nullable;

public class AlarmService extends Service {

    private Thread workThread ;
    private Handler uiHandler;
    int now = 0;

    public AlarmService() {
    }

    @Override
    public void onCreate() {
        super.onCreate();
    }

    @Override
    public void onDestroy() {
        super.onDestroy();
        workThread.interrupt();
    }

    @Nullable
    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        if(workThread.isInterrupted())
            workThread.start();
        return START_STICKY;
    }



    private Runnable backgroundWork = new Runnable() {
        @Override
        public void run() {
            try {
                Thread.sleep(50);
                now++;

            } catch (InterruptedException e) {
                throw new RuntimeException(e);
            }
        }

    };
}