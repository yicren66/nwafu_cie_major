package com.example.myapplication;

import android.annotation.SuppressLint;
import android.content.ContentValues;
import android.content.Context;
import android.database.Cursor;
import android.database.SQLException;
import android.database.sqlite.SQLiteDatabase;
import android.database.sqlite.SQLiteOpenHelper;

import androidx.annotation.Nullable;

public class DBAdapter {
    private static final String DB_NAME = "student.db";
    private static final String DB_TABLE = "studentinfo";
    private static final int DB_VERSION = 1;

    public static final String KEY_ID ="_id";
    public static final String KEY_NAME = "name";
    public static final String KEY_CLASS= "class";


    private SQLiteDatabase db;
    private  final Context context;
    private DBOpenHelper dbOpenHelper;


    public static class DBOpenHelper extends SQLiteOpenHelper{
        public DBOpenHelper(@Nullable Context context, @Nullable String name, @Nullable SQLiteDatabase.CursorFactory factory, int version) {
            super(context, name, factory, version);
        }

        private static final String DB_CREATE ="create table "+
                DB_TABLE+"("+KEY_ID+" integer primary key autoincrement, "+
                KEY_NAME + " text not null, " + KEY_CLASS + " text not null)";

        @Override
        public void onCreate(SQLiteDatabase sqLiteDatabase) {
            sqLiteDatabase.execSQL(DB_CREATE);
        }

        @Override
        public void onUpgrade(SQLiteDatabase sqLiteDatabase, int i, int i1) {
            sqLiteDatabase.execSQL("DROP TABLE IF EXISTS " + DB_TABLE);
            onCreate(sqLiteDatabase);
        }
    }

    @SuppressLint("Range")
    private Student[] ConvertToStudent (Cursor cursor){
        int resultCounts = cursor.getCount();
        if (resultCounts == 0 || !cursor.moveToFirst()){
            return null;
        }
        Student[]students = new Student[resultCounts];

        for(int i = 0;i<resultCounts;i++){
            students[i] = new Student();
            students[i].Name = cursor.getString(cursor.getColumnIndex(KEY_NAME));
            students[i].Number =cursor.getString(cursor.getColumnIndex(KEY_ID));
            students[i].Classname = cursor.getString(cursor.getColumnIndex(KEY_CLASS));
            cursor.moveToNext();
        }
        return students;
    }


    public DBAdapter(Context context) {
        this.context = context;
    }
    public void open()throws SQLException{
        dbOpenHelper = new DBOpenHelper(context,DB_NAME,null,DB_VERSION);
        try {
            db = dbOpenHelper.getWritableDatabase();
        }catch (SQLException ex){
            db = dbOpenHelper.getReadableDatabase();
        }
    }

    public void close(){
        if(db != null){
            db.close();
            db = null;
        }
    }

    public long insert(Student student){
        ContentValues newValues = new ContentValues();

        newValues.put(KEY_ID,student.getNumber());
        newValues.put(KEY_NAME,student.getName());
        newValues.put(KEY_CLASS,student.getClassname());

        return db.insert(DB_TABLE,null,newValues);
    }

    public long deletALLData(){
        return db.delete(DB_TABLE,null,null);
    }

    public long deleteOneDate(long id){
        return db.delete(DB_TABLE,KEY_ID + "=" + id,null);
    }

    public Student[] getALLData(){
        Cursor result = db.query(DB_TABLE,new String[]{KEY_NAME,KEY_ID,KEY_CLASS},null,null,null,null,null);
        return ConvertToStudent(result);
    }


}
