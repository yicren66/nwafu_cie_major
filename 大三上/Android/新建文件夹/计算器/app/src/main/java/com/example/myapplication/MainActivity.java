package com.example.myapplication;

import static com.example.myapplication.R.id.C;

import android.annotation.SuppressLint;
import android.content.Intent;
import android.os.Bundle;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;

import androidx.activity.EdgeToEdge;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.graphics.Insets;
import androidx.core.view.ViewCompat;
import androidx.core.view.WindowInsetsCompat;

public class MainActivity extends AppCompatActivity implements View.OnClickListener {

    private TextView output;

    private String FirstNumber="";

    private String SecondNumber="";

    private String operater="";

    private String result="";

    private String showText = "";

    private boolean ifresult = false;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        EdgeToEdge.enable(this);
        setContentView(R.layout.activity_main);
        output = findViewById(R.id.Output);
        findViewById(R.id.C).setOnClickListener(this);
        findViewById(R.id.CE).setOnClickListener(this);
        findViewById(R.id.Root).setOnClickListener(this);
        findViewById(R.id.plus).setOnClickListener(this);
        findViewById(R.id.one).setOnClickListener(this);
        findViewById(R.id.two).setOnClickListener(this);
        findViewById(R.id.three).setOnClickListener(this);
        findViewById(R.id.minus).setOnClickListener(this);
        findViewById(R.id.four).setOnClickListener(this);
        findViewById(R.id.five).setOnClickListener(this);
        findViewById(R.id.six).setOnClickListener(this);
        findViewById(R.id.multiply).setOnClickListener(this);
        findViewById(R.id.seven).setOnClickListener(this);
        findViewById(R.id.eight).setOnClickListener(this);
        findViewById(R.id.nine).setOnClickListener(this);
        findViewById(R.id.divide).setOnClickListener(this);
        findViewById(R.id.dot).setOnClickListener(this);
        findViewById(R.id.zore).setOnClickListener(this);
        findViewById(R.id.negative).setOnClickListener(this);
        findViewById(R.id.equal).setOnClickListener(this);
        ViewCompat.setOnApplyWindowInsetsListener(findViewById(R.id.main), (v, insets) -> {
            Insets systemBars = insets.getInsets(WindowInsetsCompat.Type.systemBars());
            v.setPadding(systemBars.left, systemBars.top, systemBars.right, systemBars.bottom);
            return insets;
        });
    }

    @SuppressLint("NonConstantResourceId")
    @Override
    public void onClick(View view) {
        String inputText;
        if(view.getId() == R.id.Root){
            inputText ="√";
        }else {
            inputText =((TextView) view).getText().toString();
        }
        if(ifresult)
        {
            ifresult = false;
            showText = "";
        }

        if (view.getId() == R.id.C) {
            clear();
        }
        else if (view.getId() == R.id.CE) {
            CancelOne();
        }
        else if (view.getId() == R.id.plus) {
            operater = inputText;
            refresh(showText + inputText);
        }
        else if (view.getId() == R.id.minus) {
            operater = inputText;
            refresh(showText + inputText);
        }
        else if (view.getId() == R.id.multiply) {
            operater = inputText;
            refresh(showText + inputText);
        }
        else if (view.getId() == R.id.divide) {
            operater = inputText;
            refresh(showText + inputText);
        }
        else if (view.getId() == R.id.equal) {
            calculate();
        }
        else if (view.getId() == R.id.negative) {
            if(operater.equals(""))
            {
                FirstNumber = "-" + FirstNumber;
                showText = FirstNumber;
            }
            else {
                SecondNumber = "-" + SecondNumber;
                showText = FirstNumber + operater + SecondNumber;
            }
            refresh(showText);
        }
        else if (view.getId() == R.id.Root) {
            double num1 = Double.parseDouble(FirstNumber);
            num1 = Math.sqrt(num1);
            showText = Double.toString(num1);
            refresh(showText);
            result = Double.toString(num1);
            FirstNumber = result;
        }
        else{
            if(operater.equals(""))
            {
                FirstNumber = FirstNumber + inputText;
            }
            else{
                SecondNumber = SecondNumber + inputText;
            }

            if(showText.equals("0") && !inputText.equals(".")) {
                refresh(inputText);
            }
            else {
                refresh(showText + inputText);

                //refresh(SecondNumber);
            }
        }



    }

    private void calculate() {
        if (FirstNumber.isEmpty() || SecondNumber.isEmpty()) {
            refresh("Error: No input");
            return;
        }

        try {
            double num1 = Double.parseDouble(FirstNumber);
            double num2 = Double.parseDouble(SecondNumber);

            switch (operater) {
                case "+":
                    showText = Double.toString(num1 + num2);
                    break;
                case "-":
                    showText = Double.toString(num1 - num2);
                    break;
                case "×":
                    showText = Double.toString(num1 * num2);
                    break;
                case "/":
                    if (num2 == 0) {
                        showText = "Error: Division by zero";
                    } else {
                        showText = Double.toString(num1 / num2);
                    }
                    break;
                default:
                    showText = "Error: Invalid operator";
            }
            FirstNumber = "";
            operater = "";
            SecondNumber = "";
            refresh(showText);
            result =showText;
            FirstNumber = result;
            ifresult = true;
        } catch (NumberFormatException e) {
            refresh("Error: Invalid number");
        }
    }



    private void CancelOne() {
        if (!SecondNumber.isEmpty()) {
            // 如果正在输入第二个数字，则删除 SecondNumber 的最后一位
            SecondNumber = SecondNumber.substring(0, SecondNumber.length() - 1);
        } else if (!operater.isEmpty()) {
            // 如果运算符存在，删除运算符
            operater = "";
        } else if (!FirstNumber.isEmpty()) {
            // 如果运算符不存在，删除 FirstNumber 的最后一位
            FirstNumber = FirstNumber.substring(0, FirstNumber.length() - 1);
        }

        if(operater.equals(""))
        {
            showText = FirstNumber;
        }
        else {
            showText = FirstNumber + operater + SecondNumber;
        }
        refresh(showText);


    }

    private void clear() {
        refresh("0");
        showText = "";
        FirstNumber = "";
        operater = "";
        SecondNumber = "";
    }

    private void refresh(String text)
    {
        showText = text;
        output.setText(showText);
    }

}