package com.example.myapplication;

import android.content.Context;
import android.database.Cursor;
import android.database.sqlite.SQLiteDatabase;
import android.os.Bundle;
import android.util.Log;
import android.view.MenuItem;
import android.view.View;
import android.widget.AdapterView;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ListView;
import android.widget.PopupMenu;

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
    SQLiteDatabase db;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);

        String mdataname = getFilesDir() + "/test.db";
        db = openOrCreateDatabase(mdataname, Context.MODE_PRIVATE,null);

        editName = findViewById(R.id.NameEdit);
        editClass = findViewById(R.id.ClassEdit);
        editNumber = findViewById(R.id.NumberEdit);

        Button AddStudentButton = findViewById(R.id.AddMember);
        tvList = findViewById(R.id.Listtable);
        AddStudentButton.setOnClickListener(this::onClick);
        tvList.setOnItemLongClickListener(new AdapterView.OnItemLongClickListener() {
            @Override
            public boolean onItemLongClick(AdapterView<?> adapterView, View view, int i, long l) {
                showPopMune(view,i);
                return true;
            }

            public void showPopMune(View view,int position){
                PopupMenu popMune =new PopupMenu(MainActivity.this,view);
                getMenuInflater().inflate(R.menu.pop_mune,popMune.getMenu());

                popMune.setOnMenuItemClickListener(new PopupMenu.OnMenuItemClickListener() {
                    @Override
                    public boolean onMenuItemClick(MenuItem menuItem) {
                        if (menuItem.getItemId() == R.id.delete_item) {
                            Student dstudent = studentList.get(position);

                        String deleteitem = "delete from Studenttable where id =?";
                        db.execSQL(deleteitem,new String[]{dstudent.getNumber()});
                        updatelist();
                            return true;
                        }

                        return false;
                    }
                });

                popMune.show();

            }
        });


        String eql = "create table if not exists Studenttable(" +
                "name char(20)," +
                "id char(20)," +
                "class char(20),"+
                "primary key(id)" +
                ")";
        db.execSQL(eql);

        updatelist();


        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });
    }

    public void onClick(View view){
        if(view.getId()==R.id.AddMember){
            Student tempstudent = new Student(editName.getText().toString()
                    ,editClass.getText().toString()
                    ,editNumber.getText().toString());
            String Additem = "insert into Studenttable (name,id,class) values (?,?,?) ";
            db.execSQL(Additem,new String[]{tempstudent.getName(),tempstudent.getNumber(),tempstudent.getClassname()});
            Log.d("DB_Insert", "Added student: " + tempstudent.getName());
            updatelist();
        }
    }

    public void updatelist() {
        studentList.clear();

        int i = 0;
        String Namel[] = new String[20];
        String idl[] = new String[20];
        String classl[] = new String[20];
        String cn[] = new String[]{"name","id","class"};
        Cursor cursor = db.query("Studenttable",cn,null,null,null,null,null);
        while (cursor.moveToNext()){
            Namel[i] = cursor.getString(cursor.getColumnIndexOrThrow("name"));
            idl[i] = cursor.getString(cursor.getColumnIndexOrThrow("id"));
            classl[i] = cursor.getString(cursor.getColumnIndexOrThrow("class"));
            i++;
        }
        cursor.close();

        studentList = Student.getStudent(i, Namel ,  idl ,  classl);
        Studentadapter studentadapter = new Studentadapter(this,studentList);
        tvList.setAdapter(studentadapter);
        studentadapter.notifyDataSetChanged();

    }




}