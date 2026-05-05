import java.io.*;
import java.util.*;

// Base Class
abstract class KnowledgeResource {
    protected static int idCounter = 1;
    protected int resourceID;
    protected String title;
    protected String department;

    public KnowledgeResource(String title, String department) {
        this.resourceID = idCounter++;
        this.title = title;
        this.department = department;
    }

    public abstract String getDetails();

    public void saveToFile() {
        try (BufferedWriter writer = new BufferedWriter(new FileWriter("resources.txt", true))) {
            writer.write(this.getClass().getSimpleName() + "," + this.getDetails() + "\n");
        } catch (IOException e) {
            System.out.println("Error saving to file: " + e.getMessage());
        }
    }

    public static void readFromFile() {
        try (BufferedReader reader = new BufferedReader(new FileReader("resources.txt"))) {
            String line;
            System.out.println("\n--- Resources in File ---");
            while ((line = reader.readLine()) != null) {
                System.out.println(line.replace(",", " | "));
            }
        } catch (IOException e) {
            System.out.println("Error reading from file: " + e.getMessage());
        }
    }

    @Override
    public String toString() {
        return "ID: " + resourceID + ", Title: " + title + ", Department: " + department;
    }
}

// Derived Class: EBook
class EBook extends KnowledgeResource {
    private String author;
    private double fileSizeMB;

    public EBook(String title, String department, String author, double fileSizeMB) {
        super(title, department);
        this.author = author;
        this.fileSizeMB = fileSizeMB;
    }

    @Override
    public String getDetails() {
        return resourceID + "," + title + "," + department + "," + author + "," + fileSizeMB;
    }

    @Override
    public String toString() {
        return super.toString() + ", Author: " + author + ", File Size: " + fileSizeMB + "MB";
    }
}

// Derived Class: PrintedJournal
class PrintedJournal extends KnowledgeResource {
    private int volume;
    private String publisher;

    public PrintedJournal(String title, String department, int volume, String publisher) {
        super(title, department);
        this.volume = volume;
        this.publisher = publisher;
    }

    @Override
    public String getDetails() {
        return resourceID + "," + title + "," + department + "," + volume + "," + publisher;
    }

    @Override
    public String toString() {
        return super.toString() + ", Volume: " + volume + ", Publisher: " + publisher;
    }
}

// Template-like class using Generics
class ResourceCollection<T extends KnowledgeResource> {
    private List<T> resources = new ArrayList<>();

    public void addResource(T resource) {
        resources.add(resource);
        resource.saveToFile();
    }

    public void displayAllResources() {
        System.out.println("\n--- Displaying All Resources ---");
        for (T res : resources) {
            System.out.println(res);
        }
    }
}

// Main Class
public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        ResourceCollection<KnowledgeResource> collection = new ResourceCollection<>();

        while (true) {
            System.out.println("\n--- Knowledge Resource Management ---");
            System.out.println("1. Add EBook");
            System.out.println("2. Add Printed Journal");
            System.out.println("3. Display All Resources");
            System.out.println("4. Load from File");
            System.out.println("5. Exit");
            System.out.print("Choose an option: ");

            int choice = sc.nextInt();
            sc.nextLine(); // consume newline

            switch (choice) {
                case 1 -> {
                    System.out.print("Enter Title: ");
                    String title = sc.nextLine();
                    System.out.print("Enter Department: ");
                    String dept = sc.nextLine();
                    System.out.print("Enter Author: ");
                    String author = sc.nextLine();
                    System.out.print("Enter File Size (MB): ");
                    double size = sc.nextDouble();
                    sc.nextLine();
                    KnowledgeResource ebook = new EBook(title, dept, author, size);
                    collection.addResource(ebook);
                }
                case 2 -> {
                    System.out.print("Enter Title: ");
                    String title = sc.nextLine();
                    System.out.print("Enter Department: ");
                    String dept = sc.nextLine();
                    System.out.print("Enter Volume: ");
                    int volume = sc.nextInt();
                    sc.nextLine(); // consume newline
                    System.out.print("Enter Publisher: ");
                    String publisher = sc.nextLine();
                    KnowledgeResource journal = new PrintedJournal(title, dept, volume, publisher);
                    collection.addResource(journal);
                }
                case 3 -> collection.displayAllResources();
                case 4 -> KnowledgeResource.readFromFile();
                case 5 -> {
                    System.out.println("Exiting...");
                    return;
                }
                default -> System.out.println("Invalid choice!");
            }
        }
    }
}
