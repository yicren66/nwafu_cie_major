package test1;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.util.Scanner;
import parser.MyNewGrammar;
import parser.MyNewGrammarTokenManager;
import parser.SimpleCharStream;
import parser.SimpleNode;
import parser.Token;

public class test1 {
	
	public static void main(String[] args) throws IOException {
		System.out.println("Reading from standard input...");
		
		Scanner scanner=new Scanner(System.in);
		String filename=scanner.next();
		File file =new File(filename);
		
		FileInputStream in=new FileInputStream(file);
		//SimpleCharStream scs=new SimpleCharStream(in);//获取输入流中的单个字符
		
	    MyNewGrammar parser = new MyNewGrammar(in);
	    try
	    {
	      SimpleNode n = parser.Start();
	      parser.print();
	      n.dump("");
	      System.out.println("Thank you.");
	    }
	    catch (Exception e)
	    {
	      System.out.println("Oops.");
	      System.out.println(e.getMessage());
	    }
	    
	    in.close();
	}
}



