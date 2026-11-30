package yuan;

import java.util.concurrent.atomic.AtomicInteger;

public class VariableNameGenerator {
	private static int counter = 0;
	private static final String BASE_NAME = "T";
	
    public static String newVariableName() 
    {
        ++counter;
        return BASE_NAME+counter;
    }
    public static void resetCounter() {
        counter = 0;
    }
}
