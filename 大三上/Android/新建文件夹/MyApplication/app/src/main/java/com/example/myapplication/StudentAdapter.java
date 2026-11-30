package com.example.myapplication;

import static java.security.AccessController.getContext;

import android.annotation.SuppressLint;
import android.content.Context;
import android.os.Bundle;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.ArrayAdapter;
import android.widget.BaseAdapter;
import android.widget.Button;
import android.widget.EditText;
import android.widget.ListView;
import android.widget.TextView;
import android.widget.Toast;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

import java.util.ArrayList;
import java.util.List;

public class StudentAdapter extends BaseAdapter {
    private Context context;
    private List<Student> studentList; // 学生数据列表

    // 构造函数
    public StudentAdapter(Context context, List<Student> studentList) {

        this.context = context;
        this.studentList = studentList;
    }

    @Override
    public int getCount() {
        return studentList.size();
    }

    @Override
    public Object getItem(int i) {
        return null;
    }

    @Override
    public long getItemId(int i) {
        return 0;
    }

    public View getView(int position, View convertView, ViewGroup parent) {
        convertView = LayoutInflater.from(context).inflate(R.layout.student_list_item,parent,false);

        TextView tname = (TextView) convertView.findViewById(R.id.List_name);
        TextView tclass = (TextView) convertView.findViewById(R.id.List_class);
        TextView tnum = (TextView) convertView.findViewById(R.id.List_num);

        tname.setText(studentList.get(position).getName());
        tclass.setText(studentList.get(position).getClassname());
        tnum.setText(studentList.get(position).getNumber());

        return convertView;

    }


}
