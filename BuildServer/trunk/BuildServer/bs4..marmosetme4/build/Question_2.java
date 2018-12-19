import java.io.File;
import java.util.Scanner;

// Create a method that takes in an array and a value and returns where the last point that value is in the array
// This one is fairly straight forward, just remember parameters can be anything and have many

public class Question_2 {
	
	public static void evenNumbers (Scanner input) {
		int sum = 0;
		int count = 0;
		int evenCount = 0;
		
		while (input.hasNextInt()) {
			int num = input.nextInt();
			sum += num;
			count++;
			
			if (num % 2 == 0) {
				evenCount++;
			}
		}
		
		System.out.println(count + " numbers, sum = " + sum);
		System.out.println(evenCount + " evens (" + (double) evenCount / count + ")%");
	}
	
}
