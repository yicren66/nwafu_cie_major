package com.example.myapplication;

import java.util.ArrayList;
import java.util.List;

public class Student {
    private String Name;
    private String Classname;
    private String Number;

    public Student(String name, String classname, String number)
    {
        Name = name;
        Classname = classname;
        Number = number;
    }



    public String getName(){
        return Name;
    }
    public String getNumber(){
        return Number;
    }

    public String getClassname(){
        return Classname;
    }

    public static List<Student> getStudent(int num,String Namel[] , String idl[] , String classl[] )
    {
        List<Student> studentlist = new ArrayList<>();

        for(int i = 0 ;i<num;i++)
        {
            Student st = new Student(Namel[i] , idl[i] , classl[i]);
            studentlist.add(st);
        };
        return studentlist;
    }



}
