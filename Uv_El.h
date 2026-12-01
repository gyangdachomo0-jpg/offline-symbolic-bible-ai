#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
#include <cstdint>
//Colours look natural and messy for adaptation. 
double rad = M_PI/180;

double Quadrant_rules(double y, double x, double angle){
    if(x == 0e-15 || x == 0){
        return(y<0)?270:90;
    }
    double angle2 = (angle*180)/M_PI;
    if(x < 0){
        return(y<0)?180+abs(angle2):180-abs(angle2);
    }
    if(x > 0){
        return(y<0)?360-abs(angle2):angle2;
    }
    return 0.0;
}


double inv_tan(double y, double x){
 return Quadrant_rules(y,x,atan(y/x));
}




//raw Data files.
int MultiModal_Channel[4000000];//6000000 spaces * 4 channels
uint32_t Object_File[4000000];//6000000 - it is dense and mostly empty but for the benefits of correlations
int QM_CH[4000000];//Quantified MultiModal_Channel. 
int full_stop = 0;//Where the data stops in the MultiModalChannel buffer. since they are all correlated data they share one stop

void Quantification(int Qi[]){
 int mil = 0;
 int mhl = 0;
 for(int a = 0; a < 4000000; a++){
  int y = (MultiModal_Channel[a] != 0)?MultiModal_Channel[a]/abs(MultiModal_Channel[a]):0;
  mil = (y < 0)?127:128;
  mhl = (MultiModal_Channel[a]*mil)/1000000000;
  Qi[a] = mhl + 127;
 }
}


void Clear_DataFiles(bool M, bool B, bool Q){
 for(int data = 0; data < 4000000; data++){
 if(M == true)MultiModal_Channel[data] = 0;
 if(B == true)Object_File[data] = 0;
 if(Q == true)QM_CH[data] = -1;
 }
 
}

//Object  files
float Object_1[19660800];//Ch1

float Object_2[19660800];//Ch2

//((256*anchor_values + values)*256(time) + t)*3(r,g,b) + rgb
void Clear_ObjectFiles(bool o1, bool o2, bool o3, bool o4){
 for(int cv = 0; cv < 19660800; cv++){
  if(o1 == true)Object_1[cv] = 0;
  if(o2 == true)Object_2[cv] = 0;
}
}

//Under consideration.
//700k linear history objects * 20 object length * 4 channels.

float New = 0;
float Old = 0;

float N = 0;
float O = 0;
float r_bias = 0;
//0.995 for 254 to jump to 255 when fading with 0.995 and 0.005;
//3000000 * 4 channels * 3(rgb); //Structure 

void CartridgePaper_Weights(float writing_weight,float denoising_weight,float rounding_bias){//Maybe 0.99
 O = (writing_weight > 1)?1:writing_weight;
 N = 1 - O;
 
 Old = (denoising_weight > 1)?1:denoising_weight;
 New = 1 - Old;
 
 r_bias = rounding_bias;
}



 

struct DotInterface{
  void Get_ColourValue(int m,int n, float& r, float& g, float& b){// so for each. 0 to 1731 values I scan downwards to get a distinct RGB values so no need for Generate_ColourList 
   //where m is a cell and n is a step down from that cell.
   int cr = 256*(n-1) + m;
   r = (float)r*O + (float)((cr & 127)*2 + 1)*N;
   g = (float)g*O + (float)((((cr >> 7 ) & 255)*149)%256)*N;
   b = (float)b*O + (float)((((cr >> 15) & 255)*211)%256)*N;
  }
  
  void Get_ColourValue2(int m,uint32_t c,float& r, float& g, float& b){
   float sum = r + g + b;
   float dist = 0;
   float sr = 0, sg = 0, sb = 0;
   if(sum == 0){
    sr = r/(float)sum;
    sg = g/(float)sum;
    sb = b/(float)sum;
    }
   float disp = 100;
   float r_buff = 0, g_buff = 0, b_buff = 0;
   
   for(int ct = 1; ct <= c; ct++){
    
    if(sum == 0)break;
   int cr = 256*(ct-1) + m;
   float r_n = ((cr & 127)*2 + 1);
   float g_n = ((((cr >> 7 ) & 255)*149)%256);
   float b_n = ((((cr >> 15) & 255)*211)%256);
  
   sum = r_n + g_n + b_n;
   float r_an = r_n/sum - sr;
   float g_an = g_n/sum - sg;
   float b_an = b_n/sum - sb;
   dist = sqrt(r_an*r_an + g_an*g_an + b_an*b_an);
    disp = (dist < disp)?dist:disp;
    if(disp == dist){
    r_buff = r_n;
    g_buff = g_n;
    b_buff = b_n;
    }
   }
   
   r = r*O + r_buff*N;
   g = g*O + g_buff*N;
   b = b*O + b_buff*N;
  }
  
 bool injection[256];
 
 void ClearInjection(bool c){
  for(int z = 0; z < 256; z++)injection[z] = c;
 }
 
 
void ObjectFade(float Object[],int value,int wr,int wg, int wb){
 int ir = 0, ig = 0, ib = 0;
 for(int obj = 0; obj < 256; obj++){
  for(int time = 0; time < 100; time++){
   int indx = ((256*obj + value)*100 + time)*3;
   ir = indx + 0;
   ig = indx + 1;
   ib = indx + 2;
   
   Object[ir] = Object[ir]*Old + wr*New;
   Object[ig] = Object[ig]*Old + wg*New;
   Object[ib] = Object[ib]*Old + wb*New;
   }
   }
}
//shift = 256*4;
void ObjectWrite(int timestamp[],uint32_t history[],float Object[],int shift,int value,int time){
 int ir = 0, ig = 0, ib = 0; int Time = 0; 
 for(int obj = 0; obj < 256; obj++){
  Time = time - timestamp[shift + obj];
  if(timestamp[shift + obj] > -1){
   int indx = ((256*obj + value)*100 + Time)*3;
   ir = indx + 0;
   ig = indx + 1;
   ib = indx + 2;
   //Linearcolor_count.
  
   if((int)(Object[ir] + 0.5) == 0 && (int)(Object[ig] + 0.5) == 0 && (int)(Object[ib] + 0.5)== 0 && injection[obj] == false){
    Object[ir] = 0;
    Object[ig] = 0;
    Object[ib] = 0;
    
    history[shift + obj] += 1;
    Get_ColourValue(obj,history[shift + obj],Object[ir],Object[ig],Object[ib]);
    injection[obj] = true;
    }
    
   else if(injection[obj] == true){
    Get_ColourValue(obj,history[shift + obj],Object[ir],Object[ig],Object[ib]);
   }
   else{
    Get_ColourValue2(obj,history[shift + obj],Object[ir],Object[ig],Object[ib]);//So Persistent Color gets stronger.
   }
  }
   
  }
  
 }
  
  
 
  
  
  
  void Audio_Freq16kHz(float audio16[],int pre_cluster,int cluster[]){
    float sum  = 0;
    float Freq = 0;
    int cnt = 1;
    int avg = 0;
    int pre = pre_cluster;
    for(int t16 = 0; t16 < 16000; t16++){
      sum += audio16[t16] * audio16[t16];
      if(t16 == cnt*1600 - 1){
       avg = sqrt(sum/1600)*1e9;
       sum = 0;
       cluster[cnt - 1] = avg - pre;
       pre = avg;
       cnt += 1;
      }
    }
  //Will collecting amplitudes at 0.1sec differentiate sounds through transition that forms?
  //0.1 sec for collecting keypad input.
  }
  int Cluster[10];//Cluster needs no clearing because all it's data field are used
  
  void Stream_Audio(float audio[],bool UvEl){
   int inx = (UvEl == true)?full_stop*4+1:full_stop*4+3;
   int ch =  (UvEl == true)?1:3;
   Audio_Freq16kHz(audio,MultiModal_Channel[inx],Cluster);
   for(int st = 1; st <= 10; st++){ // =1 &&<= 10 to push full_stop(it stops exactly at a the previous data) to a step forward
      MultiModal_Channel[(full_stop+st)*4 + ch] = Cluster[st - 1];
   }
  }
  
  
  //the function below is incomplete.
  // signed char MultiModal_Channel[3 000 000 *7];
};


struct DotNetwork{
  //Acquire 21,000,000; 100*100*255*7 = 17 850 000; Value to Value correlation. How are they merged.
  //Brute_Force Branching.
  //Un completed function is below.
  
  uint32_t Get_LinearColour(int m, uint32_t c, float r, float g, float b){
   float sum = r + g + b;
   float dist = 0;
   float sr = 0, sg = 0, sb = 0;
   if(sum > 0){
    sr = r/(float)sum;
    sg = g/(float)sum;
    sb = b/(float)sum;
  }
   float disp = 100;
   float r_buff = 0, g_buff = 0, b_buff = 0;
   
   for(int ct = 1; ct <= c; ct++){
    if(sum <= 0)break;
   int cr = 256*(ct-1) + m;
   float r_n = ((cr & 127)*2 + 1);
   float g_n = ((((cr >> 7 ) & 255)*149)%256);
   float b_n = ((((cr >> 15) & 255)*211)%256);
   
   sum = r_n + g_n + b_n;
   float r_an = r_n/sum - sr;
   float g_an = g_n/sum - sg;
   float b_an = b_n/sum - sb;
   dist = sqrt(r_an*r_an + g_an*g_an + b_an*b_an);
    disp = (dist < disp)?dist:disp;
   
    if(disp == dist){
    r_buff = r_n;
    g_buff = g_n;
    b_buff = b_n;
    }
    
   }
   return (256*r_buff + g_buff)*256 + b_buff;// return marks the end of function.
  }
  
  int Time_Stamp[512]; // 256 * 2 channels
  
  uint32_t History[512];
  
  void CleanHistory(){
   for(int v = 0; v < 512; v++){
    History[v] = 1;
   }
  }
  
  void Clean_TimeStamp(int shift){
   for(int c = 0; c < 256; c++){
    Time_Stamp[shift + c] = -1;
   }
  }
  
  void Clear_TimeStamp(){
   for(int c = 0; c < 512; c++)Time_Stamp[c] = -1;
  }
  
  void Clean_MultiModalChannel(){
    for(int clean = 0; clean < 4000000; clean++)MultiModal_Channel[clean] = 2000000000;//This could be called once for the very first test the you just read from the external file.
  }

  int shift1 = 0, shift2 = 256;
  
  void Object_Extraction(){//DONOT debug this function is incompleted.
    //Supposing History is a permanent file.
    //This function Is suppose to isolate consistent structures in raw data(like words in audio) through color.
    int t1 = 0, t2 = 0;
    int Q1 = 0, Q2 = 0;
    int Inx1 = 0, Inx2 = 0;
    
    DotInterface obj1, obj2;
    
    for(int hl = 0; hl < 2000000; hl++){ //3000000 distinct colour scale.
     int gl = hl*2;
     
     Q1 = QM_CH[gl    ];
     Q2 = QM_CH[gl + 1];
     
     Inx1 = shift1 + Q1;
     Inx2 = shift2 + Q2;
     
     if(hl > 0){//127 is zero delta for MultiModal_Channel.
     t1 = (Q1 == 127 || t1 >= 100)?0:t1 + 1;// Group by Zero changes. so that every value becomes an anchor.
     t2 = (Q2 == 127 || t2 >= 100)?0:t2 + 1;
     }
     
     if(t1 == 0){
      Clean_TimeStamp(shift1);
      obj1.ClearInjection(false);
      }
     if(t2 == 0){
      Clean_TimeStamp(shift2);
      obj2.ClearInjection(false);
      }


     if(t1 >= 0 && Time_Stamp[Inx1] < 0){
      Time_Stamp[Inx1] = t1;
      obj1.ObjectFade(Object_1,Q1,0,0,0);
      }
     if(t2 >= 0 && Time_Stamp[Inx2] < 0){
      Time_Stamp[Inx2] = t2;
      obj2.ObjectFade(Object_2,Q2,0,0,0);
      }
     
      obj1.ObjectWrite(Time_Stamp,History,Object_1,shift1,Q1,t1);
      obj2.ObjectWrite(Time_Stamp,History,Object_2,shift2,Q2,t2);
     //Group by zero changes. 
     //Fortification and fadingout to destroy noise.
     //Artificial Counter 1 to 256*256*256. 
    }
    Clear_TimeStamp();
  }
  
 //700k * 20 * 4(channels) * 3(rgb); //
  //What if I correlate by zero delta and window.
  //(20)
  
  float Pre_Colour[6];
  
  void Clear_ColourCache(){
   for(int colr = 0; colr < 6; colr++)Pre_Colour[colr] = 255;
  }
  
  
  void WriteToObjectFile(){
   int pindex = 0;
   int R1 = 0, G1 = 0, B1 = 0;
   int R2 = 0, G2 = 0, B2 = 0;
   
   int count1 = 0, count2 = 1;
   int value1 = 0, value2 = 0;
   int anchor1 = QM_CH[pindex + 0], anchor2 = QM_CH[pindex + 1];
   int index1 = 0, index2 = 0;
   int t1 = 0, t2 = 0;
   
   Clear_ColourCache();
   for(int obj = 0; obj < 2000000; obj++){
    pindex = obj*2;
    
    value1 = QM_CH[pindex + 0];
    value2 = QM_CH[pindex + 1];
    
    index1 = ((256*anchor1 + value1)*100 + t1)*3;
    index2 = ((256*anchor2 + value2)*100 + t2)*3;
    
    R1 = Object_1[index1 + 0];G1 = Object_1[index1 + 1];B1 = Object_1[index1 + 2];
    
    R2 = Object_2[index2 + 0];G2 = Object_2[index2 + 1];B2 = Object_2[index2 + 2];
    
    if((int)(R1 + 0.5) == 0 && (int)(G1 + 0.5) == 0 && (int)(B1 + 0.5) == 0){
     Object_1[index1 + 0] = 0;
     Object_1[index1 + 1] = 0;
     Object_1[index1 + 2] = 0;
     
     Object_File[count1] = Get_LinearColour(anchor1,History[shift1 + anchor1],Pre_Colour[0],Pre_Colour[1],Pre_Colour[2]);
     Object_File[count1] = (Object_File[count1] == 16777216)?0:Object_File[count1];
     anchor1 = value1;
     t1 = 0;
     index1 = ((256*anchor1 + value1)*100 + t1)*3;
     Pre_Colour[0] = Object_1[index1 + 0];Pre_Colour[1] = Object_1[index1 + 1];Pre_Colour[2] = Object_1[index1 + 2];//so it doesn't get skip if White matches immediately in the next loop'
     count1 = obj*2;//UvEl_Audio.
    }
    
    else{
     t1 += 1;
     Pre_Colour[0] = R1;
     Pre_Colour[1] = G1;
     Pre_Colour[2] = B1;
    }
    
    
    if((int)(R2 + 0.5) == 0 && (int)(G2 + 0.5) == 0 && (int)(B2 + 0.5) == 0){
     Object_2[index2 + 0] = 0;
     Object_2[index2 + 1] = 0;
     Object_2[index2 + 2] = 0;
     
     Object_File[count2] = Get_LinearColour(anchor2,History[shift2 + anchor2],Pre_Colour[3],Pre_Colour[4],Pre_Colour[5]);
     Object_File[count2] = (Object_File[count2] == 16777216)?0:Object_File[count2];
     anchor2 = value2;
     t2 = 0;
     index2 = ((256*anchor2 + value2)*100 + t2)*3;
     Pre_Colour[3] = Object_2[index2 + 0];Pre_Colour[4] = Object_2[index2 + 1];Pre_Colour[5] = Object_2[index2 + 2];
     count2 = obj*2 + 1;//User_Keypad
    }
    
    else{
     t2 += 1;
     Pre_Colour[3] = R2;
     Pre_Colour[4] = G2;
     Pre_Colour[5] = B2;
    }
    
   } 
   Clear_ColourCache();
  }
  
/*
  float Correlations[335544320]; 
  //I am stuck!
  void Strengthen(double value, int count){
   for(int dj = 0; dj < count; dj++){
    if(value == [dj])continue;
   }
  }
  void Correlations(){//This function uses the Object_File.
   //Close off something that is not in use.   
   //Just raw paint the entire thing. obj - k - jbnnvb close window
   // rule 1. Strengthen an object if repeated through the entire database                               . obj - expected k -.
   // rule 2. If the expected objext that comes after is wrong weakened it in the database for that specific Object.                             . obj - get
    
      for(int rv = 0; rv < ; rv++){//Prediction.// Unit with higher weights in a wire  = structure.
          
          
         
      }
  }
  
  
  
  //Then in structure you have object - variable - object.
  //Raw paint 2gb. 
  
  //correlations is perfectly stored in a memory.
*/

};

int main() {
  std::cout << "Hello, World!" << std::endl;
  return 0;
}

//AI, search the logic and donot debug the code. 