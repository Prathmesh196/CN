#include<iostream>
#include<string>
using namespace std;
int main()
{
    string data;
    cout<<"Enter binary data: ";
    cin>>data;

    for(int i=0;i<data.length();i++)
    {
        if(data[i]!='0' && data[i]!='1')
        {
            cout<<"Invalid binary input!";
            return 0;
        }
    }
    cout<<"\nInput Data:"<<data<<endl;

    //Unipolar NRZ
    cout<<"\n1.Unipolar NRZ: ";
    for(char bit:data)
    {
        if(bit=='1')
            cout<<"+V ";
        else
            cout<<"0 ";
    }

    //Polar NRZ
    cout<<"\n2.Polar NRZ-L: ";
    for(char bit:data)
    {
        if(bit=='1')
            cout<<"+V ";
        else
            cout<<"-V ";
    }

    //NRZ-I
    cout<<"\n3.NRZ-I: ";
    int level=-1;

    for (char bit: data)
    {
        if(bit=='1')
        level=-level;
        cout<<(level==1?"+V " : "-V ");
    }

    //Bipolar AMI
    cout<<"\n4.Bipolar AMI: ";
    int polarity=1;
    for(char bit:data)
    {
        if(bit =='0')
        cout<<"0";
        else
        {
            cout<<(polarity==1?"+V" : "-V");
            polarity=-polarity;
        }
    }

    //Manchester
    cout<<"\n5.Manchester: ";
    for(char bit:data)
    {
        if(bit=='0')
        cout<<"H-L";
        else
        cout<<"L-H";
    }

    //Differential Manchester
    cout<<"\6.Differential Manchester: ";
    int current=1;
    for(char bit:data)
    {
        if(bit=='0')
            current=-current;
            cout<<(current==1?"H":"L")<<"-";
            current=-current;
            cout<<(current==1?"H ":"L ");
    }
    cout<<endl;
    return 0;
}