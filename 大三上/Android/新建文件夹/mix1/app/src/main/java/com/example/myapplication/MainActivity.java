package com.example.myapplication;

import android.annotation.SuppressLint;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.os.Message;
import android.os.Messenger;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;

import androidx.activity.EdgeToEdge;
import androidx.annotation.NonNull;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

import java.text.BreakIterator;


public class MainActivity extends AppCompatActivity {

    private Button buttonStart;
    private static TextView secondText;
    private TextView firstText;
    private static Handler handler = new Handler(Looper.getMainLooper());


    @SuppressLint("MissingInflatedId")
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);

        final Intent AlarmService = new Intent(this, timeService.class);
        startService(AlarmService);

        buttonStart = findViewById(R.id.ButtonOpen);
        secondText = findViewById(R.id.timeText);
        firstText = findViewById(R.id.returntext);

        buttonStart.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                int SUBACTIVITY1 = 1;
                Intent intent = new Intent(MainActivity.this, SecondActivity.class);
                startActivityForResult(intent,SUBACTIVITY1);
            }
        });



        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });
    }

    @Override
    public void onActivityResult(int requestCode,int resultCode,Intent data)
    {
        super.onActivityResult(requestCode,resultCode,data);
        if(resultCode == MainActivity.RESULT_OK) {
            Uri uridata = data.getData();
            firstText.setText(uridata.toString());
        }
    }

    public static void UpdateGUI(int point){
        handler.post(new Runnable() {
            @Override
            public void run() {
                String strp = String.valueOf(point);
                secondText.setText(strp);
            }
        });
    }


}