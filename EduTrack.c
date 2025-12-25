#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//Struct data mahasiswa
struct Mahasiswa {
	char nama[100];
	long long nim;
	float nilai;
	int attendance;
};

char studnameinp[100];		//Tempat data untuk search nilai di function studentm()
long long studentNIMinp;	//Tempat data untuk search nilai di function studentm()

struct Mahasiswa sunib;
FILE* fptr;

void menu();
void admin();
void login();
void admin();
void ranking();
void studentmenu();
void adminmenu();
void addstudent();
void searchscore();
void viewstudent();
void deletestudent();
void studentm();

//Function buat delete line sebelumnya
void delete_lines(int n) {
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            printf("\x1b[1F"); 
            printf("\x1b[2K"); 
        }
        printf("\r");
    }
}

//Function Menu pertama
int a = 1;
void menu(){
	printf("=================================\n"); 
	printf("      Welcome to SUNIBMAYA\n");
	printf("=================================\n");
	puts("");
	printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");
	printf("      1. Login\n");
	printf("      2. Exit\n");
	printf("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\n");
	
	if(a > 2 || a < 1){						//Message kalau input awal di luat range 1-2
		printf("*Input a valid action.\n");
	}
	printf("      Input action (1-2): ");
	scanf("%d", &a);
	
	if(a == 1){								//Masuk ke Menu kedua
		system("cls");
		login();
	}
	else if(a > 2 || a < 1){				//Input validation
		a = 0;
		system("cls");
		menu();
	}
}

//Function Menu kedua
int studentwrong;	//Buat message "Student not found" di line 90
int adminwrong; 	//Buat message "Wrong password" di line 86
int loginvalid = 0; //Buat input validation di line 94
void login(){
	int choice;
	printf("================================\n");
	printf("          Login menu\n");
	printf("          1. Admin\n");
	printf("          2. Student\n");
	printf("          3. Back\n");
	printf("================================\n");

	if(adminwrong == 1){
		printf("Wrong password.\n");					//Message kalau input password setelah pilih admin salah
		adminwrong = 0;
	}
	if(studentwrong == 1){
        printf("Student not found.\n");					//Message kalau input nama student dan NIM tidak ada yang match
		studentwrong = 0;
	}
	if(loginvalid == 1){
		printf("Please input a valid option.\n");		//Message kalau input option di luar range 1-3
		loginvalid = 0;
	}
	
	printf("Enter your choice (1-3) : ");
	scanf("%d", &choice);
	if(choice == 1){
		admin();
	}
	else if(choice == 2){
		studentm();
	}
	else if(choice == 3){
		system("cls");
		menu();
	}
	else{
		loginvalid = 1;
		system("cls");
		login();
	}
}

//Function untuk cek password admin
void admin(){
	char pass[20];
	adminwrong = 0;
	strcpy(pass,"admin12345");		//Password admin
	char passinput[20];
	printf("Enter password : ");
	scanf("%s", passinput);
	
	if(strcmp(pass, passinput) != 0){
		adminwrong = 1;
		system("cls");
		login();
	}
	else{
		system("cls");
		adminmenu();
	}
	
}

int adminvalidoption; //Buat message input validation option menu admin di line 155
void adminmenu(){
	
	adminvalidoption = 0;
	
	printf("========================================\n");
	printf("             Admin menu :\n");
	printf("========================================\n");
	printf("        1. Add student data.\n");
	printf("        2. View student data.\n");
	printf("        3. Delete student data.\n");
	printf("        4. Back.\n");
	printf("========================================\n");
	
	int choiceadmin;
	printf("Enter your choice : ");
	if(adminvalidoption == 1){
		printf("Enter a valid option.\n");
	}
	scanf("%d", &choiceadmin);
	
	if(choiceadmin == 1){
		system("cls");
		addstudent();
	}
	else if(choiceadmin == 2){
		system("cls");
		viewstudent();
	}
	else if(choiceadmin == 3){
		system("cls");
		deletestudent();
	}
	else if(choiceadmin == 4){
		system("cls");
		login();
	}
	else{
		system("cls");
		adminvalidoption = 1;
		adminmenu();
	}
}

//Function buat nambah data student
void addstudent(){
	int change = 0;
	printf("========================================\n");
	printf("  Enter student name : ");
	scanf(" %[^\n]", sunib.nama);							//Dapetin Nama student
	getchar();
	
	sunib.nim = 0;
	do{
		printf("  Enter studen NIM : ");
		scanf("%lld", &sunib.nim);							//Dapetin NIM student
		if(sunib.nim < 0 || sunib.nim > 10000000000){		//Input validation NIM harus di range 0 - 1.000.000.000
			delete_lines(1);
			if(change == 1) delete_lines(1);
            printf("  Invalid NIM.\n");
            change = 1;
        }
	} while(sunib.nim < 0 || sunib.nim > 10000000000);
	if(change == 1){
		delete_lines(2);
	}
	else{
		delete_lines(1);
	}
	printf("  Enter student NIM : %lld\n", sunib.nim);
	
	change = 0;
	do{
		printf("  Enter student score (0 - 100): ");
		scanf("%f", &sunib.nilai);							//Dapetin Nilai student, bisa desimal
		if(sunib.nilai < 0 || sunib.nilai > 100){			//Input validation Nilai harus di range 0 - 100
			delete_lines(1);
			if(change == 1) delete_lines(1);
            printf("  Invalid score. Input 0 - 100.\n");
            change = 1;
        }
	} while(sunib.nilai < 0 || sunib.nilai > 100);
	if(change == 1){
		delete_lines(2);
	}
	else{
		delete_lines(1);
	}
	printf("  Enter student score : %.2f\n", sunib.nilai);

	change = 0;
	do{
		printf("  Enter student attendance count (0-150) : ");
		scanf("%d", &sunib.attendance);						//Dapetin jumlah attendance student
		if(sunib.attendance < 0 || sunib.attendance > 150){ //Input validation attendance harus di range 0 - 150
			delete_lines(1);
			if(change == 1) delete_lines(1);
            printf("  Invalid number. Input 0 - 150.\n");
            change = 1;
        }
	} while(sunib.attendance < 0 || sunib.attendance > 150);
	if(change == 1){
		delete_lines(2);
	}
	else{
		delete_lines(1);
	}
	printf("  Enter student attendance count : %.2f\n", sunib.nilai);
	change = 0;
	
	printf("========================================\n");
	fptr = fopen("studentlist.txt", "a");
	if(fptr == NULL){
		printf("Failed to open file for writing.\n");
		return;
	}
	fprintf(fptr, "%s;%lld;%.2f;%d\n", sunib.nama, sunib.nim, sunib.nilai, sunib.attendance);		//Save data ke file
	fclose(fptr);
	printf("Student saved to studentlist.txt\n");
	
	system("cls");
	adminmenu();
}

//Function buat liat list student data
void viewstudent(){
    fptr = fopen("studentlist.txt", "r");
    if(fptr == NULL){
        printf("No student data found.\n");
        return;
    }

    printf("        Student List:\n");
    printf("-------------------------------\n");

	//Buat ngeprint data siswa satu satu dari file
    while(fscanf(fptr, "%[^;];%lld;%f;%d\n", sunib.nama, &sunib.nim, &sunib.nilai, &sunib.attendance) != EOF){
        printf("Name  : %s\n", sunib.nama);
        printf("NIM   : %lld\n", sunib.nim);
        printf("Score : %.2f\n", sunib.nilai);
        printf("-------------------------------\n");
    }

    fclose(fptr);
    
    adminmenu();
}

//Function Buat hapus data student tertentu
void deletestudent(){
    long long targetNIM;
    int found = 0;

	printf("=================================\n");
    printf("Enter student NIM to delete : ");
    scanf("%lld", &targetNIM);

	//Buat file baru (file dengan data student yang sudah dihapus) buat ganti file lama (file dengan data student yang masih lengkap)  
    FILE *temp;
    fptr = fopen("studentlist.txt", "r");
    temp = fopen("temp.txt", "w");

    if(fptr == NULL || temp == NULL){
        printf("File error.\n");
        return;
    }

	//Buat search data student mana yang di delete
    while(fscanf(fptr, "%[^;];%lld;%f;%d\n", sunib.nama, &sunib.nim, &sunib.nilai, &sunib.attendance) != EOF){
        if(sunib.nim != targetNIM){
            fprintf(temp, "%s;%lld;%.2f;%d\n", sunib.nama, sunib.nim, sunib.nilai, sunib.attendance);
        } else {
            found = 1;
        }
    }

    fclose(fptr);
    fclose(temp);

    remove("studentlist.txt");
    rename("temp.txt", "studentlist.txt");

    if(found){
        printf("Student data deleted.\n");
    } else {
        printf("Student not found.\n");
    }	
	printf("=================================\n");
	
    adminmenu();
}

//Function student menu
int studentvalidation = 0; //Validation input student menu
void studentmenu(){
	
	printf("===================================\n"); 
	printf("          Student menu :\n");
	printf("          1.See score.\n");
	printf("          2.Rankings.\n");
	printf("          3.Back.\n");
	printf("===================================\n"); 
	
	int studentchoice;
	
	if(studentvalidation == 1){
		studentvalidation = 0;
		printf("Please input a valid choice.\n");
	}
	printf("Enter your choice (1-3) : ");
	scanf("%d", &studentchoice);
	
	if(studentchoice == 1){
		system("cls");
		searchscore();
	}
	else if(studentchoice == 2){
		system("cls");
		ranking();
	}
	else if(studentchoice == 3){
		system("cls");
		login();
	}
	else{
		studentvalidation = 1;
		system("cls");
		studentmenu();
	}
		
}

//Function buat cek apakah data student ada yang match dengan hasil input atau tidak
void studentm(){
	
	int nemu = 0;
	strcpy(studnameinp,"");
	studentNIMinp = 0;
	studentwrong = 0;
	
    printf("     Enter student name : ");
    scanf(" %[^\n]", studnameinp);
    printf("     Enter student NIM : ");
    scanf("%lld", &studentNIMinp);
	
    fptr = fopen("studentlist.txt", "r");
    if(fptr == NULL){
        printf("File not found.\n");
        return;
    }

    while(fscanf(fptr, "%[^;];%lld;%f;%d\n", sunib.nama, &sunib.nim, &sunib.nilai, &sunib.attendance) != EOF){		//Scan satu satu dari file kemudian jika ada maka akan lanjut ke menu student
        if(strcmp(sunib.nama, studnameinp) == 0 && sunib.nim == studentNIMinp){
            nemu = 1;
            break;
        }
    }

    fclose(fptr);

    if(nemu == 0){
		studentwrong = 1;
		system("cls");
		login();
    }
	else{
		system("cls");
        studentmenu();
	}
	
}

//Function untuk melihat score dari student
void searchscore(){
    char studnameinput[100];
    long long studNIMinput;
    int found = 0;
	
    fptr = fopen("studentlist.txt", "r");
    if(fptr == NULL){
        printf("File not found.\n");
        return;
    }

    while(fscanf(fptr, "%[^;];%lld;%f;%d\n", sunib.nama, &sunib.nim, &sunib.nilai, &sunib.attendance) != EOF){
        if(strcmp(sunib.nama, studnameinp) == 0 && sunib.nim == studentNIMinp){						//Dicek satu satu dengan inputan di function studentm()
           	system("cls");    
			printf("========================================\n");
            printf("Name  : %s\n", sunib.nama);
            printf("NIM   : %lld\n", sunib.nim);
            printf("Score : %.2f\n", sunib.nilai);
            if(sunib.attendance >= 100){			//cek eligibility 
				printf("Eligibile for test.\n");
			}
			else {
				printf("Not eligibile for test.\n");				
			}
            found = 1;
            break;
        }
    }

    fclose(fptr);

	printf("========================================\n");
    studentmenu();
}

//Function ranking student dari paling tinggi ke rendah (Descending)
void ranking(){
    struct Mahasiswa list[100];		//Buat struct untuk menyimpan semua data file
    int count = 0;

    fptr = fopen("studentlist.txt", "r");
    if(fptr == NULL){
        printf("File not found.\n");
        return;
    }

	float total = 0;
	
    while(fscanf(fptr, "%[^;];%lld;%f;%d\n", list[count].nama, &list[count].nim, &list[count].nilai, &list[count].attendance) != EOF){
        total += (float)list[count].nilai;		//Buat menghitung total nilai yang nanti akan dijadikan average
        count++;
    }
    fclose(fptr);
	
	//Sorting Bubble
    for(int i = 0; i < count - 1; i++){
        for(int j = i + 1; j < count; j++){
            if(list[i].nilai < list[j].nilai){
                struct Mahasiswa temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

	printf("=================================================================================\n");
    printf("                                   RANKING\n");
    
    for(int i = 0; i < count; i++){
        printf("%d. %-20s | NIM: %20lld | Score: %20.2f\n", i + 1, list[i].nama, list[i].nim, list[i].nilai);
    }
	printf("=================================================================================\n");
    printf("                         AVERAGE SCORE : %.2f\n", total/count);
    printf("                         HIGHEST SCORE : %.2f\n", list[0].nilai);
    printf("                          LOWEST SCORE : %.2f\n", list[count-1].nilai);
	printf("=================================================================================\n");
    studentmenu();
    
}

int main() {
	
	menu();
	system("cls");
	
	printf("================================\n"); //32
	printf(" Thank you for using SUNIBMAYA.\n");
	printf("================================\n");
	
	return 0;
}
