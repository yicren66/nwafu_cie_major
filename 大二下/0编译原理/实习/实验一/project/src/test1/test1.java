package test1;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.util.Scanner;

import parser.MyNewGrammarTokenManager;
import parser.SimpleCharStream;
import parser.Token;

public class test1 {
	
	public static void main(String[] args) throws FileNotFoundException {
		Scanner scanner=new Scanner(System.in);
		String filename=scanner.next();
		File file =new File(filename);
		
		FileInputStream in=new FileInputStream(file);
		SimpleCharStream scs=new SimpleCharStream(in);//获取输入流中的单个字符
		
		MyNewGrammarTokenManager my=new MyNewGrammarTokenManager(scs);
		
		Token token=new Token();
		String result;
		while(true) {
			token=my.getNextToken();
			if(token.kind == 0) {
				break;
			}
			result= String.valueOf(token.kind)+"    "+token.toString() ;
			System.out.println(result);
		}
		
		//表明文件
	    //词法分析器输入流  SimpleCharStream
	    //TokenManager（SimpleCharStream)
	    // while     token.
	}
}