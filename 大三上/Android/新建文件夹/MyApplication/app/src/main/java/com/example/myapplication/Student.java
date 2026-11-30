package com.example.myapplication;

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


}
