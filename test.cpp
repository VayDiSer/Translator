#include "translator.h"
#include <gtest/gtest.h>

TEST(test, add)
{
    Translator a;
    EXPECT_EQ(a.calculate("7+8"), 15.0);
}

TEST(test, sub)
{
    Translator a;
    EXPECT_EQ(a.calculate("15-6"), 9.0);
}

TEST(test, mul)
{
    Translator a;
    EXPECT_EQ(a.calculate("6*7"), 42.0);
}

TEST(test, div)
{
    Translator a;
    EXPECT_EQ(a.calculate("56/7"), 8.0);
}

TEST(test, priority)
{
    Translator a;
    EXPECT_EQ(a.calculate("15-3*4"), 3.0);
}

TEST(test, skobki)
{
    Translator a;
    EXPECT_EQ(a.calculate("(12-4)*6"), 48.0);
}

TEST(test, veshestvenie)
{
    Translator a;
    EXPECT_EQ(a.calculate("12.75-3.25*2"), 6.25);
}

TEST(test, div_zero1)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("8/0"));
    EXPECT_ANY_THROW(a.calculate("5/(15-15)"));
}

TEST(test, negative)
{
    Translator a;
    EXPECT_EQ(a.calculate("8-15"), -7.0);
    EXPECT_EQ(a.calculate("15+-7"), 8.0);
    EXPECT_EQ(a.calculate("3.5*-2"), -7.0);
    EXPECT_EQ(a.calculate("3.5*(-2)"), -7.0);
    EXPECT_EQ(a.calculate("-12-8"), -20.0);
}

TEST(test, skobka)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("(2+1*(3-5)"));
    EXPECT_ANY_THROW(a.calculate("2+1)*(3-5)"));
    EXPECT_EQ(a.calculate("((3+4)*2-5)/3"), 3.0);
    EXPECT_EQ(a.calculate("10/(2+3)*4-1"), 7.0);
}

TEST(test, operators)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("5 +* 2"));
    EXPECT_ANY_THROW(a.calculate("*"));
    EXPECT_ANY_THROW(a.calculate("6 + 4*"));
    EXPECT_ANY_THROW(a.calculate("9 +"));
    EXPECT_ANY_THROW(a.calculate("+"));
    EXPECT_ANY_THROW(a.calculate("/"));
    EXPECT_ANY_THROW(a.calculate("*"));
    EXPECT_ANY_THROW(a.calculate("--8"));
    EXPECT_ANY_THROW(a.calculate("12-"));
}

TEST(test, spaces) {
    Translator a;
    EXPECT_EQ(a.calculate(" 8 + 9 "), 17.0);
    EXPECT_EQ(a.calculate("6 + 7"), 13.0);
    EXPECT_EQ(a.calculate("( 15 - 5 ) * 4"), 40.0);
    EXPECT_EQ(a.calculate("18 - 3 * 5"), 3.0);
    EXPECT_ANY_THROW(a.calculate("2 4+6"));
}

TEST(test, bolshie) {
    Translator a;
    EXPECT_EQ(a.calculate("1500000+2500000"), 4000000.0);
    EXPECT_NEAR(a.calculate("0.00003+0.00004"), 0.00007, 1e-15);
    EXPECT_EQ(a.calculate("0+0"), 0.0);
    EXPECT_EQ(a.calculate("5-5"), 0.0);
}

TEST(test, number)
{
    Translator a;
    EXPECT_ANY_THROW(a.calculate("3+4.5.6"));
    EXPECT_ANY_THROW(a.calculate("4..5"));
    EXPECT_ANY_THROW(a.calculate("7.."));
    EXPECT_ANY_THROW(a.calculate("..9"));
    EXPECT_ANY_THROW(a.calculate("5+xyz"));
    EXPECT_ANY_THROW(a.calculate("8@2"));
    EXPECT_ANY_THROW(a.calculate("6#3"));
    EXPECT_ANY_THROW(a.calculate("4.+3"));
    EXPECT_ANY_THROW(a.calculate("3+.7"));
    EXPECT_ANY_THROW(a.calculate(""));
    EXPECT_ANY_THROW(a.calculate("5."));
    EXPECT_ANY_THROW(a.calculate(".8"));
}

TEST(test, power) {
    Translator a;
    EXPECT_EQ(a.calculate("3^4"), 81.0);       
    EXPECT_EQ(a.calculate("5^2"), 25.0);       
    EXPECT_EQ(a.calculate("7^0"), 1.0);        
    EXPECT_EQ(a.calculate("9^1"), 9.0);        
}

TEST(test, power_priority) {
    Translator a;
    EXPECT_EQ(a.calculate("3*2^4"), 48.0);     
    EXPECT_EQ(a.calculate("2^4*3"), 48.0);     
    EXPECT_EQ(a.calculate("2^3^2"), 512.0);   
}

TEST(test, power_with_parentheses) {
    Translator a;
    EXPECT_EQ(a.calculate("(3+4)^2"), 49.0);   
    EXPECT_EQ(a.calculate("3^(1+2)"), 27.0);    
}

TEST(test, power_decimal) {
    Translator a;
    EXPECT_NEAR(a.calculate("16^0.5"), 4.0, 1e-10);    
    EXPECT_NEAR(a.calculate("25^0.5"), 5.0, 1e-10);    
    EXPECT_NEAR(a.calculate("4^-1"), 0.25, 1e-10);    
}

TEST(test, complex_expressions) {
    Translator a;
    EXPECT_EQ(a.calculate("(3+5)*(7-2)"), 40.0);        
    EXPECT_EQ(a.calculate("15/(3+2)*4-6"), 6.0);           
    EXPECT_NEAR(a.calculate("2.5+3.75*2-1.25"), 8.75, 1e-10);
}

TEST(test, edge_cases) {
    Translator a;
    EXPECT_EQ(a.calculate("0*15"), 0.0);
    EXPECT_EQ(a.calculate("15/1"), 15.0);
    EXPECT_EQ(a.calculate("1^100"), 1.0);
    EXPECT_EQ(a.calculate("100^0"), 1.0);
}

TEST(test, multiple_operations) {
    Translator a;
    EXPECT_EQ(a.calculate("2+3+4+5"), 14.0);
    EXPECT_EQ(a.calculate("2*3*4"), 24.0);
    EXPECT_EQ(a.calculate("20-5-3-2"), 10.0);
    EXPECT_EQ(a.calculate("100/2/5"), 10.0);
}

TEST(test, mixed_spacing) {
    Translator a;
    EXPECT_EQ(a.calculate("2+ 3*4"), 14.0);
    EXPECT_EQ(a.calculate("(5+3)*2 "), 16.0);
    EXPECT_EQ(a.calculate(" 10 / 2 + 3 "), 8.0);
}

TEST(test, negative_power) {
    Translator a;
    EXPECT_NEAR(a.calculate("2^-2"), 0.25, 1e-10);        
    EXPECT_NEAR(a.calculate("10^-1"), 0.1, 1e-10);        
    EXPECT_NEAR(a.calculate("5^-0"), 1.0, 1e-10);         
}

TEST(test, decimal_power) {
    Translator a;
    EXPECT_NEAR(a.calculate("8^(1/3)"), 2.0, 1e-10);      
    EXPECT_NEAR(a.calculate("27^(1/3)"), 3.0, 1e-10);     
    EXPECT_NEAR(a.calculate("4^1.5"), 8.0, 1e-10);        
}

TEST(test, large_numbers) {
    Translator a;
    EXPECT_EQ(a.calculate("999999+1"), 1000000.0);
    EXPECT_EQ(a.calculate("1000000-1"), 999999.0);
    EXPECT_NEAR(a.calculate("0.000001*1000000"), 1.0, 1e-10);
}

TEST(test, order_of_operations) {
    Translator a;
    EXPECT_EQ(a.calculate("3+4*5^2"), 103.0);             
    EXPECT_EQ(a.calculate("(3+4)*5^2"), 175.0);           
    EXPECT_EQ(a.calculate("2^2*3+4"), 16.0);              
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}