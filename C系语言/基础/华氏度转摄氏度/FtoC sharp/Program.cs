// See https://aka.ms/new-console-template for more information

using System;

namespace FtoC_sharp
{
    class Program
    {
        static void Main(string[] args)
        {
            string fTemp = Console.ReadLine();
            int intfTemp = Convert.ToInt32(fTemp);
            int cTemp = (intfTemp - 32) * 5 / 9;
            Console.WriteLine("Celsius = " + cTemp);
            
        }
    }
}