
#include<iostream>

using namespace std;

class LibraryItem
{
private:
    char title[50], author[50], dueDate[20];
    int issued;

public:
    LibraryItem(char t[], char a[], char d[])
    {
        strcpy(title,t);
        strcpy(author,a);
        strcpy(dueDate,d);
        issued=0;
    }

    char* getTitle()
    {
        return title;
    }

    int getIssued()
    {
        return issued;
    }

    void setIssued(int s)
    {
        issued=s;
    }

    virtual void checkOut()=0;
    virtual void returnItem()=0;
    virtual void displayDetails()=0;

    virtual ~LibraryItem(){}
};

class Book : public LibraryItem
{
public:
    Book(char t[], char a[], char d[]) : LibraryItem(t,a,d){}

    void checkOut()
    {
        if(getIssued()==0)
        {
            setIssued(1);
            cout<<"Book Issued Successfully\n";
        }
        else
            cout<<"Already Issued\n";
    }

    void returnItem()
    {
        setIssued(0);
        cout<<"Book Returned Successfully\n";
    }

    void displayDetails()
    {
        cout<<"\nBook: "<<getTitle();
    }
};

class DVD : public LibraryItem
{
public:
    DVD(char t[], char a[], char d[]) : LibraryItem(t,a,d){}

    void checkOut()
    {
        setIssued(1);
        cout<<"DVD Issued Successfully\n";
    }

    void returnItem()
    {
        setIssued(0);
        cout<<"DVD Returned Successfully\n";
    }

    void displayDetails()
    {
        cout<<"\nDVD: "<<getTitle();
    }
};

int main()
{
    LibraryItem *items[10];
    int count=0, choice;
    char title[50],author[50],date[20];

    do
    {
        cout<<"\n\n1.Add Book";
        cout<<"\n2.Add DVD";
        cout<<"\n3.Display";
        cout<<"\n4.Check Out";
        cout<<"\n5.Return";
        cout<<"\n6.Exit";
        cout<<"\nEnter Choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                if(count<10)
                {
                    cout<<"Enter Title: ";
                    cin>>title;
                    cout<<"Enter Author: ";
                    cin>>author;
                    cout<<"Enter Due Date: ";
                    cin>>date;

                    items[count]=new Book(title,author,date);
                    count++;
                }
                break;

            case 2:
                if(count<10)
                {
                    cout<<"Enter Title: ";
                    cin>>title;
                    cout<<"Enter Author: ";
                    cin>>author;
                    cout<<"Enter Due Date: ";
                    cin>>date;

                    items[count]=new DVD(title,author,date);
                    count++;
                }
                break;

            case 3:
                for(int i=0;i<count;i++)
                    items[i]->displayDetails();
                break;

            case 4:
            case 5:
                cout<<"Enter Title: ";
                cin>>title;

                for(int i=0;i<count;i++)
                {
                    if(strcmp(items[i]->getTitle(),title)==0)
                    {
                        if(choice==4)
                            items[i]->checkOut();
                        else
                            items[i]->returnItem();
                    }
                }
                break;

            case 6:
                cout<<"Thank You!";
                break;

            default:
                cout<<"Invalid Choice";
        }

    }while(choice!=6);

    for(int i=0;i<count;i++)
        delete items[i];

    return 0;
}
