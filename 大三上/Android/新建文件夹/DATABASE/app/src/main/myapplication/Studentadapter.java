package com.example.myapplication;

import android.content.Context;
import android.text.Layout;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.BaseAdapter;
import android.widget.TextView;

import java.util.List;

public class Studentadapter extends BaseAdapter {

    private Context context;
    private List<Student> studentList;

    Studentadapter(Context context,List<Student> myList){
        this.context = context;
        this.studentList = myList;
    }

    @Override
    public int getCount() {
        return studentList.size();
    }

    @Override
    public Object getItem(int i) {
        return studentList.get(i);
    }

    @Override
    public long getItemId(int i) {
        return i;
    }

    @Override
    public View getView(int i, View view, ViewGroup viewGroup) {
        view = LayoutInflater.from(context).inflate(R.layout.list_item,viewGroup,false);
        TextView nameText = view.findViewById(R.id.List_name);
        TextView idText = view.findViewById(R.id.List_num);
        TextView classText = view.findViewById(R.id.List_class);


        nameText.setText(studentList.get(i).getName());
        idText.setText(studentList.get(i).getNumber());
        classText.setText(studentList.get(i).getClassname());

        return view;
    }
}
