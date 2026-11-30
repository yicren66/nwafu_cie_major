package com.example.myapplication;

import android.annotation.SuppressLint;
import android.os.Bundle;
import android.view.MenuItem;
import android.view.View;
import android.widget.AdapterView;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ListView;
import android.widget.PopupMenu;
import android.widget.Toast;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

import java.util.ArrayList;
import java.util.List;

public class MainActivity extends AppCompatActivity {

    private EditText editName;
    private EditText editClass;
    private EditText editNumber;
    private Student[] students = new Student[20];
    private ListView tvList;
    private List<Student> studentList = new ArrayList<>();
    private StudentAdapter adapter;
    private DBAdapter DBadapter;
    private DBOpenHelper db;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);

        editName = findViewById(R.id.NameEdit);
        editClass = findViewById(R.id.ClassEdit);
        editNumber = findViewById(R.id.NumberEdit);


        Button AddStudentButton = findViewById(R.id.AddMember);

        tvList = findViewById(R.id.Listtable);

        studentList.add(new Student("张三", "计算机科学", "301"));
        adapter = new StudentAdapter(this,studentList);
        tvList.setAdapter(adapter);

        tvList.setOnItemLongClickListener(new AdapterView.OnItemLongClickListener() {
            @Override
            public boolean onItemLongClick(AdapterView<?> adapterView, View view, int position, long id) {
                showPopupMenu(view, position);
                return false;
            }

            @SuppressLint("ResourceType")
            private void showPopupMenu(View view, int position) {
                PopupMenu popupMenu = new PopupMenu(MainActivity.this,view);
                getMenuInflater().inflate(R.menu.pop_mune, popupMenu.getMenu());

                popupMenu.setOnMenuItemClickListener(new PopupMenu.OnMenuItemClickListener() {
                    @Override
                    public boolean onMenuItemClick(MenuItem item) {
                        if (item.getItemId() == R.id.delete_item) {
                            // 删除操作
                            studentList.remove(position); // 删除列表中的项

                            adapter.notifyDataSetChanged(); // 更新适配器
                            Toast.makeText(MainActivity.this, "删除成功", Toast.LENGTH_SHORT).show();
                            return true;
                        }
                        return false;
                    }
                });
                popupMenu.show();
            }
        });



        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });
    }

    protected void onStart(){
        super.onStart();

        db = DBOpenHelper.get;
    }

}