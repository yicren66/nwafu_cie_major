package com.example.thread;

import android.app.Service;
import android.content.Intent;
import android.os.Handler;
import android.os.IBinder;
import android.os.Message;

public class AlarmService extends Service {

    private Thread workThread;
    private static int t_psec = 0;  // 百分秒
    private static int t_sec = 0;   // 秒
    private static int t_min = 0;   // 分钟
    private long pre_long = 0;  // 上次时间
    private boolean run_flag = false;  // 控制计时是否进行
    private int flag = 0;
    private static long startTime = 0;
    private boolean isRunning = false;

    public AlarmService() {
    }

    @Override
    public IBinder onBind(Intent intent) {
        // TODO: Return the communication channel to the service.
        throw new UnsupportedOperationException("Not yet implemented");
    }

    @Override
    public void onCreate() {
        super.onCreate();
        // 确保线程只有在未创建的情况下创建
        if (workThread == null) {
            workThread = new Thread(backgroundwoork, "workThread");
        }
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        // 仅在线程没有启动的情况下调用 start()
        if (!isRunning) {
            startTime = System.currentTimeMillis();
            isRunning = true;
            workThread = new Thread(backgroundwoork, "workThread");
            workThread.start();
        }
        return START_STICKY;
    }

    @Override
    public void onDestroy() {
        super.onDestroy();
        isRunning = false;
        if (workThread != null) {
            workThread.interrupt();
            try {
                workThread.join();
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
    }

    public static void resetTimer() {
        startTime = System.currentTimeMillis(); // 重置开始时间
        t_sec = 0;
        t_min = 0;
        t_psec = 0;
    }

    private Runnable backgroundwoork = new Runnable() {
        @Override
        public void run() {
            while (isRunning) {
                try {
                    Thread.sleep(10); // 每 20 毫秒更新一次，以获得更平滑的更新
                } catch (InterruptedException e) {
                    if (!isRunning) return; // 如果被中断则退出
                    e.printStackTrace();
                }

                long currentTime = System.currentTimeMillis();
                long elapsedTime = currentTime - startTime;

                // 更新百分秒
                t_psec = (int)(elapsedTime / 10); // 每10毫秒增加1个百分秒
                // 计算秒和分钟
                t_sec = t_psec / 100; // 从百分秒转为秒
                t_psec = t_psec % 100; // 更新百分秒剩余部分

                t_min = t_sec / 60; // 从秒转为分钟
                t_sec = t_sec % 60; // 更新秒剩余部分

                // 如果分钟超过60，重置分钟
                if (t_min >= 60) {
                    t_min = 0;
                }
                // 更新UI
                MainActivity.updateUI(t_min, t_sec, t_psec);
                    // 小时始终为0


        }
    };
};}
