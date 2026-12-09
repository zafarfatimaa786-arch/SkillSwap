#include<iostream>
using namespace std;
inline double  addTax(const double amount)
{
    return amount +(amount * 0.10);
}
double cost(int quantity,double price)
{
    if (quantity<0 || price < 0)
        return 0;
    return quantity * price;
}
double cost(double kg, double pricePerKg)
{
    if ( kg < 0 || pricePerKg < 0)
        return 0;
    return( kg * pricePerKg) + 20;
}
  double discount (double amount, double percent=10)
{
    return amount - (amount * percent/100);
}
  int main()
{
    int pens;
    double penPrice, riceKg,ricePrice;
    cout<<"Enter number of pens and price per pen: ";
    cin>>pens>>penPrice;
    cout<<"Enter kg of rice and price per kg: ";
    cin>>riceKg>>ricePrice;
    double pensCost=cost(pens,penPrice);
    double riceCost=cost(riceKg,ricePrice);
    double subtotal=pensCost+riceCost;

    cout<<"Pens : Rs "<<pensCost<<endl;
    cout<<"Rice : Rs "<<riceCost<<endl;
    cout<<"Subtotal: Rs "<<subtotal<<endl;
    cout<<"After 10% discount: Rs "<<discount(subtotal)<<endl;
    cout<<"After 20% discount: Rs "<<discount(subtotal,20)<<endl;
    cout<<"Total with tax: Rs "<<addTax(discount(subtotal))<<endl;
     //these calls use different functions:
    //cost(2,50.0)calls the int version of price
    //cost(2.0,50.0) calls the double version wei
    cout<<"cost(2,50.0) = "<<cost(2,50.0)<<endl; 
    cout<<"cost(2.0,50.0) = "<<cost(2.0,50.0)<<endl;
    return 0;
}
