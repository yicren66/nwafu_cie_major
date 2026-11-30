package com.example.myapplication;

public class Student {
    private String name;
    private String number;
    Student(){}

    Student(String na,String nu){
        this.name = na;
        this.number = nu;
    }

    public String getName(){
        return name;
    }

    public String getNumber(){
        return number;
    }
}
