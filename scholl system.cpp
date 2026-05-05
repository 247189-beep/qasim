#include<iostream>
using namespace std;
class schol{
	string name;
	int id;
	int age;
	float hour;
	float fine;
	int base;
	float overtime;
	float bonus;
	public:
	void setdata(){
		cout << "enter details as NAME, Id and AGE  "<<endl;
		cin>>name>>id>>age;	
	}
	void getdata(){
		cout<<"te detais entered are :"<<name<<endl<<id<<endl<<age<<endl;
	}
	
	double account(){
		int choise;
		cout<<"ENTER 1 for teacher, 2 for staf ,3 for student."<<endl;
		cin>>choise;
		if(choise==1) {
    setdata();
		cout<<"enter hours of overtime "<<endl;
		cin>>hour;
		int	base=25000;
		double overtime=hour*1.5;
		double bonus=overtime*2.5;
		double s=base+overtime+bonus;
		cout<<"This is the salary of"<<s<<endl;
		getdata();		
}
else if(choise==2) {
	setdata();
		cout<<"enter hours of overtime "<<endl;
		cin>>hour;
		int	base=20000;
		double overtime=hour*1.5;
		double bonus=overtime*2.5;
	    double s=base+overtime+bonus;
	    cout<<"This is the salary of"<<s<<endl;
	    getdata();
	
}
else if(choise==3) {
	setdata();
	int standard;
		cout<<"Enter your your class standard from 1 to 12 "<<endl;
		cin>>standard;
		switch(standard) {
			case 1:{
				int base;
				base=2000;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double g=base+fine;
	cout<<"your fee is "<<g<<endl;
				getdata();
				break;	
			}
			case 2:{
				base=2500;
				int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 3:{
				base=2800;
				int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 4:{
			base=3100;
			int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
			getdata();
				break;
			}
			case 5:{
				base=3300;
			int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 6:{
				base=3500;
					int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
					getdata();
				break;
			}
			case 7:{
				base=3500;
				int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 8:{
				base=4000;
				int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 9:{
				base=4500;
			int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 10:{
				base=5000;
				int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 11:{
				base=5500;
				int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
				getdata();
				break;
			}
			case 12:{
				base=6000;
				int base;
	double fine;
		cout<<"enter fine if any ."<<endl;
		cin>>fine;
	double f=base+fine;
	cout<<"your fee is "<<f<<endl;
	
				getdata();
				break;
			}
			
	default:{
		cout<<"INVALID choise"<<endl;
		return 1;
		break;
	}
	}
   }
}
};
int main(){
	schol s;
	s.account();
	return 0;
}