package yuan;

public class Quadruple {
	public static int size = 0;
    private int innerID;
    private String operator;
    private String arg1;
    private String arg2;
    private String result;
    public Quadruple(String operator, String arg1, String arg2, String result)
    {
        super();
        this.innerID = ++size;
        this.operator = operator;
        this.arg1 = arg1;
        this.arg2 = arg2;
        this.result = result;
    }
    public Quadruple(String operator, String arg1, String arg2, int result)
    {
        this(operator, arg1, arg2, ""+result);
    }
    public String getOperator()
	{
		return this.operator;
	}
	public int getInnerID()
	{
		return this.innerID;
	}
	public String getArg()
	{
		return this.arg1+", "+this.arg2;
	}
	public void setResult(String result)
	{
		this.result = result;
	}
	public void setResult(int result)
	{
		this.result = result+"";
	}
	public String getResult()
	{
		return this.result;
	}
	public void setInnerId(int innerID)
	{
		this.innerID = innerID;
	}
}

