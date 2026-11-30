package com.example.myapplication;

import android.content.Context;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.BaseAdapter;
import android.widget.TextView;

import androidx.annotation.NonNull;

import java.util.List;

public class Studentadapter extends BaseAdapter {

    Context context;
    private List<Student> studentlist;

    public Studentadapter(Context context, List<Student> stu) {
        this.context = context;
        this.studentlist = stu;
    }

    public View getView(int position, View convertView, ViewGroup parent)
    {
        convertView = LayoutInflater.from(context).inflate(R.layout.list_item,parent,false);

        TextView text_one = convertView.findViewById(R.id.item_one);
        TextView text_two = convertView.findViewById(R.id.item_two);

        text_one.setText(studentlist.get(position).getName());
        text_two.setText(studentlist.get(position).getNumber());

        return convertView;
    }

    @Override
    public int getCount() {
        return studentlist.size();
    }

    @Override
    public Object getItem(int i) {
        return null;
    }

    @Override
    public long getItemId(int i) {
        return 0;
    }


}
