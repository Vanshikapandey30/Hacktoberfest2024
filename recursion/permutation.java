public class Permutations {
    public static void main(String[] args) {
        String str = "ABC";
        generatePermutations(str, "");
    }

    static void generatePermutations(String str, String ans) {
        // Base condition
        if (str.length() == 0) {
            System.out.println(ans);
            return;
        }

        // Recur for every remaining character
        for (int i = 0; i < str.length(); i++) {
            char ch = str.charAt(i);
            
            // Remaining string after removing current char
            String ros = str.substring(0, i) + str.substring(i + 1);
            
            // Recursive call
            generatePermutations(ros, ans + ch);
        }
    }
}
