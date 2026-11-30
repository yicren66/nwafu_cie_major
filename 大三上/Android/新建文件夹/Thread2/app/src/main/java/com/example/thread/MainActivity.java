package com.example.thread;

import android.content.Intent;
import android.os.Bundle;
import android.os.Handler;
import android.util.Log;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

public class MainActivity extends AppCompatActivity {

    private Button buttonStart;
    private Button buttonStop;
    private Button buttonReset;
    private static TextView hourText;
    private static TextView miniteText;
    private static TextView secondText;

    private boolean timerRunning = false;

    private static String updatestring;
    private static Handler handler =new Handler();

    public static void updateUI(int ho, int mi, int se){
        handler.post(new Runnable() {
            @Override
            public void run() {
                // 读取当前 TextView 的值
                int sec = Integer.parseInt(secondText.getText().toString());
                int min = Integer.parseInt(miniteText.getText().toString());
                int hou = Integer.parseInt(hourText.getText().toString());

                // 计算新的时间
                sec += se;
                min += mi;
                hou += ho;

                // 格式化为 2 位数
                String upHour = String.format("%02d", ho);
                String upMin = String.format("%02d", mi);
                String upSec = String.format("%02d", se);

                // 设置新的值
                hourText.setText(upHour);
                miniteText.setText(upMin);
                secondText.setText(upSec);
                Log.d("MainActivity", "UI Updated: " + upHour + ":" + upMin + ":" + upSec);

            }
        });

    }


    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);

        buttonStart = findViewById(R.id.ButtonStart);
        buttonStop = findViewById(R.id.ButtonStop);
        buttonReset = findViewById(R.id.ButtonReset);


        hourText = findViewById(R.id.HourText);
        miniteText = findViewById(R.id.MiniteText);
        secondText = findViewById(R.id.SecondText);

        final Intent serviceIntent = new Intent(this, AlarmService.class);

        buttonStart.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (!timerRunning) {
                    startService(serviceIntent);
                    timerRunning = true;
                }
            }
        });

        buttonStop.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (timerRunning) {
                    stopService(serviceIntent);
                    timerRunning = false;
                }
            }
        });

        buttonReset.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                AlarmService.resetTimer(); // 调用服务中的重置方法
                hourText.setText("00");
                miniteText.setText("00");
                secondText.setText("00");// 直接更新UI
            }

        });




        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });
    }
}