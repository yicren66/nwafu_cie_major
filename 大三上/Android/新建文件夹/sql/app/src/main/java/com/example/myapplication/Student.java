package com.example.myapplication;

public class Student {
    public String Name;
    public String Classname;
    public String Number;

    public Student(String name, String classname, String number)
    {
        Name = name;
        Classname = classname;
        Number = number;
    }
    public Student()
    {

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
