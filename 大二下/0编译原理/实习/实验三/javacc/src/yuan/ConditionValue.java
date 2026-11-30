package yuan;

import java.util.LinkedList;

public class ConditionValue
{
	    public LinkedList <Quadruple> trueChain = new LinkedList<>();
	    public LinkedList <Quadruple> falseChain = new LinkedList<>();
	    public ConditionValue()
		{
			
		}
	    public LinkedList<Quadruple> getTrueChain()
	    {
	        return trueChain;
	    }
	    public void setTrueChain(LinkedList<Quadruple> trueChain)
	    {
	        this.trueChain = trueChain;
	    }
	    public LinkedList<Quadruple> getFalseChain()
	    {
	        return falseChain;
	    }
	    public void setFalseChain(LinkedList<Quadruple> falseChain)
	    {
	        this.falseChain = falseChain;
	    }
	    public void mergeTrueChain(Quadruple quad)
	    {
	        trueChain.add(quad);
	    }
	    public void mergeFalseChain(Quadruple quad)
	    {
	        falseChain.add(quad);
	    }
	    public void mergeTrueChain(ConditionValue cValue)
	    {
	        trueChain.addAll(cValue.trueChain);
	    }
	    public void mergeFalseChain(ConditionValue cValue)
	    {
	        falseChain.addAll(cValue.falseChain);
	    }
	    public void backpatchTrueChain(String trueExit)
	    {
	        trueChain.forEach((quad) -> {
	            quad.setResult(trueExit);
	        });
	    }
	    public void backpatchTrueChain(int trueExit)
	    {
	        backpatchTrueChain(""+trueExit);
	    }
	    public void backpatchFalseChain(String falseExit)
	    {
	        falseChain.forEach((quad) -> {
	            quad.setResult(falseExit);
	        });
	    }
	    public void backpatchFalseChain(int falseExit)
	    {
	        backpatchFalseChain(""+falseExit);
	    }
}

