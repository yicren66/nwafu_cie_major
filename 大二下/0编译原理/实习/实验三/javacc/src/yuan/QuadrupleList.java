package yuan;

import java.util.ArrayList;
import java.util.Iterator;

public class QuadrupleList {
	  public ArrayList<Quadruple> quadrupleList = new ArrayList<Quadruple>();
	    public static boolean flag = true;
	    
	    public void addQuadruple(Quadruple info)
		{
			quadrupleList.add(info);
		}
		public void addQuadruple(int index, Quadruple info)
		{
			quadrupleList.add(index, info);
		}
		public Quadruple get(int index)
		{
			return (Quadruple) quadrupleList.get(index);
		}
		public Quadruple remove(int index)
		{
			return quadrupleList.remove(index - 1);
		}
		public void clear()
		{
			quadrupleList.clear();
			Quadruple.size = 0;
		}
		public void printList()
		{
			Iterator<Quadruple> itr = quadrupleList.iterator();
			try
			{
				while (itr.hasNext())
				{
					Quadruple tmp = (Quadruple) itr.next();
					//System.out.println(tmp.toString());
					System.out.println(tmp.getInnerID() + "  (" + tmp.getOperator() + ", " + tmp.getArg() + ", " + tmp.getResult() + ")");
				}
			}
			catch(Exception e)
			{
				e.printStackTrace();
			}
		}
	}

