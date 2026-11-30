package com.example.myapplication;

import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ListView;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

import java.util.ArrayList;
import java.util.List;

public class MainActivity extends AppCompatActivity {

    private EditText nameEdit;
    private EditText numberEdit;
    private Studentadapter studentadapter;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);

        nameEdit = findViewById(R.id.inputname);
        numberEdit = findViewById(R.id.inputnumber);
        Button button = findViewById(R.id.mainbutton);

        ListView textList = findViewById(R.id.main_list);

        List<Student> studentlist = new ArrayList<>();
        studentlist.add(new Student("Johnas","1560"));

        studentadapter = new Studentadapter(this,studentlist);
        textList.setAdapter(studentadapter);

        button.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if(nameEdit.getText()!=null && numberEdit!=null)
                {
                    String nametemp = nameEdit.getText().toString();
                    String numbertemp = numberEdit.getText().toString();

                    Student newstudent = new Student(nametemp,numbertemp);
                    studentlist.add(newstudent);

                    studentadapter = new Studentadapter(MainActivity.this,studentlist);
                    textList.setAdapter(studentadapter);

                }
            }
        });

        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });
    }
}