#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>
#include<cmath>

using i64=long long;
using ui64=unsigned long long;
using i128=__int128;
using ui128=unsigned __int128;
#define NOW_TIME chrono::system_clock::now().time_since_epoch().count()

namespace FastIO{
	static const double pw10[19] ={
		1e0,1e1,1e2,1e3,1e4,1e5,1e6,1e7,1e8,1e9,
		1e10,1e11,1e12,1e13,1e14,1e15,1e16,1e17,1e18
	};
	// 输入缓冲区 (1MB)
	static char ibuf[1<<20],*iptr=ibuf,*iend=ibuf;
	inline int getChar(){
		if(iptr == iend){
			iend=(iptr=ibuf)+fread(ibuf,1,sizeof(ibuf),stdin);
			if(iptr==iend) return EOF;
		}
		return *iptr++;
	}
	// 输出缓冲区 (1MB)
	static char obuf[1<<20],*optr=obuf;
	inline void flushBuf(){ 
		fwrite(obuf, 1, optr - obuf, stdout); 
		optr=obuf; 
	}
	// 自动刷新（程序退出时）
	struct AutoFlush {
		~AutoFlush(){ 
			flushBuf();
		}
	}_auto_flush;
	inline void putChar(char c){
		if(optr-obuf==sizeof(obuf)) 
			flushBuf();  // 用满整个缓冲区
		*optr++=c;
	}
	const char sep=' ';
	template<typename R>
	typename std::enable_if<std::is_integral<R>::value, R>::type
	re(){
		R a=0;bool neg=0;
		int ch=getChar();
		for(;(ch!='-')&&(ch<'0'||ch>'9');ch=getChar());
		if(ch=='-'){
			neg=1;
			ch=getChar();
		}
		for(;ch>='0'&&ch<='9';ch=getChar())
			a=(a<<3)+(a<<1)+(ch^48);
		return neg? (-a):(a);
	}
	double re_double(){
		double x=0,y=0.1;
		bool neg=0;
		int ch=getChar();
		for(;ch!='-'&&ch!='.'&&(ch<'0'||ch>'9');ch=getChar());
		if(ch=='-'){
			neg=1;
			ch=getChar();
		}
		for(;ch>='0'&&ch<='9'&&ch!='.';ch=getChar())
			x=x*10+(ch^48);
		if(ch=='.'){
			ch=getChar();
			for(;ch>='0'&&ch<='9';ch=getChar())
				x+=(ch^48)*y,y*=0.1;
		}
		return neg? (-x):x;
	}
	i128 re128() {
		i128 a=0;bool neg=0;
		int ch=getChar();
		for(;(ch<'0'||ch>'9')&&ch!='-';ch=getChar());
		if(ch=='-'){
			neg=true;ch=getChar();
		}
		for(;ch>='0'&&ch<='9';ch=getChar())
			a=(a<<3)+(a<<1)+(ch^48);
		return neg? (-a):a;
	}
	template<typename W>
	typename std::enable_if<std::is_integral<W>::value>::type
	wr(W n){
		ui64 u=n<0? (putChar('-'),(ui64)(-n)):(ui64)n;
		char a[50];
		int top=0;
		do{
			a[top++]=(u%10)^48;
			u/=10;
		}while(u);
		while(top)
			putChar(a[--top]);
	}
	void wr_double(double x,int prec=6){
		if(x<0){ putChar('-'); x=-x; }
		i64 ip=i64(x);
		i64 fp=i64((x-ip)*pw10[prec]+0.5);
		if(fp>=pw10[prec]){ 
			ip+=1;fp=0; 
		}  // 进位
		wr(ip);
		if(prec>0){
			putChar('.');
			char buf[20]; int top=0;
			for(int i=0;i<prec;++i){ 
				buf[top++]='0'+fp%10; 
				fp/=10; 
			}
			while(top) putChar(buf[--top]);// 定长输出 = 自动补前导零
		}
	}
	void wr128(i128 n){
		ui128 u=n<0? (putChar('-'),(ui128)(-n)):(ui128)n;
		char a[45];
		int top=0;
		do{
			a[top++]=(u%10)^48;
			u/=10;
		}while(u);
		while (top)
			putChar(a[--top]);
	}
	inline void wr(const char* s){
		while(*s)
			putChar(*s++);
	}
	inline void wr(const std::string& s){
		wr(s.c_str());
	}
	inline void wrln(){
		putChar('\n');
	}
	inline void wr(char c){
		putChar(c);
	}
	template<typename W>
	void wrln(W n){
		wr(n);
		putChar('\n');
	}
	template<typename W,typename... Args>
	void wr(W n,Args... args){
		wr(n);
		putChar(sep);
		wr(args...);
	}
	template<typename W,typename... Args>
	void wrln(W n,Args... args){
		wr(n,args...);
		putChar('\n');
	}
}
using namespace FastIO;
int main(){
	double d=re_double();
	wr_double(d,6);
	return 0;
}
/*
if (freopen("input.txt", "r", stdin) == NULL) {
perror("无法打开输入文件"); // 会在终端输出具体的 errno 信息
return 1;
}
freopen("output.txt","w",stdout);
wrln("hello");
int n=re<int>();
wrln(n,n*11,n*45);
fflush(stdout);
*/
