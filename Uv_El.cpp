#include <iostream>
#define _USE_MATH_DEFINES
#include <cmath>
#include <cstdint>
//Uvda d' Elaha (Uv_El) The CraftsManShip of God(3)


// Load: folder, prefix, number, digits -> builds name inside
//256 levels Testing levels + lines up with keypad.

//Colours look natural and messy for adaptation.
double rad = M_PI/180;
int input_count = 0;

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
int max_deviations = 0;

//the datatype chunk[size]; in the comment is the size while working in the RAM.

//raw Data files.
float Decode_Channel[255*1600];//float chunks[1600]//255 * 1600 to decode 255 levels of audio to fine 16khz array. 1600samples is 255.
uint32_t Object_File[4000000];//loaded like that chunks[10,000];
int QM_CH[4000000];//Quantified MultiModal_Channel.//loaded like that. chunks[10,000];
int full_stop = 0;//Where the data stops in the MultiModalChannel buffer. since they are all correlated data they share one stop


void Clear_DataFiles(bool M, bool B, bool Q){
  for(int data = 0; data < 4000000; data++){
    if(M == true && data < 255*16000)Data_Channel[data] = 0;
    if(B == true)Object_File[data] = 0;
    if(Q == true)QM_CH[data] = -1;
  }

}

//Object  files
float Object_1[19660800];//Ch1 loaded like that. float chunks[256*100*3] labeled 0-255;

float Object_2[19660800];//Ch2 loaded like that. float chunks[256*100*3] labeled 0-255;



//((256*anchor_values + values)*100(time) + t)*3(r,g,b) + rgb
void Clear_ObjectFiles(bool o1, bool o2){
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

//1 information from new about.
//so it collects everyinformation from 700,000 color blending— AI I want you to confirm this specifically the Give the space the entire array takes.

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
    r = (float)r*O + (float)((cr & 32767)*2 + 1)*N;
    g = (float)g*O + (float)((((cr >> 7 ) & 65535)*149)%65536)*N;
    b = (float)b*O + (float)((((cr >> 15) & 65535)*211)%65536)*N;
  }

  void Get_ColourValue2(int m,uint32_t c,float& r, float& g, float& b){
    double sum = r + g + b;
    double dist = 0;
    double sr = 0, sg = 0, sb = 0;
    if(sum > 0){
      sr = r/(double)sum;
      sg = g/(double)sum;
      sb = b/(double)sum;
    }
    double disp = 100;
    float r_buff = 0, g_buff = 0, b_buff = 0;

    for(int ct = 1; ct <= c; ct++){

      if(sum <= 0)break; // breaks because input is invalid.
      int cr = 256*(ct-1) + m;
      double r_n = ((cr & 32767)*2 + 1);
      double g_n = ((((cr >> 7 ) & 65535)*149)%65536);
      double b_n = ((((cr >> 15) & 65535)*211)%65536);

      sum = r_n + g_n + b_n;
      double r_an = r_n/sum - sr;
      double g_an = g_n/sum - sg;
      double b_an = b_n/sum - sb;
      dist = r_an*r_an + g_an*g_an + b_an*b_an;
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
    int val = 0;

    int pre = pre_cluster;
    for(int t16 = 0; t16 < 16000; t16++){
      sum += audio16[t16] * audio16[t16];
      if(t16 == cnt*1600 - 1){
        avg = sqrt(sum/1600);
        sum = 0;
        val = (avg - pre);
        mil = (val < 0)?127:128;
        mhl = val*mil;
        cluster[cnt - 1] = mhl + 127;
        pre = avg;
        cnt += 1;
      }
    }
    //Will collecting amplitudes at 0.1sec differentiate sounds through transition that forms?
    //0.1 sec for collecting keypad input.
  }
  int Cluster[10];//Cluster needs no clearing because all it's data field are used

  void Stream_Audio(float audio[]){
    int ch =  0;
    Audio_Freq16kHz(audio,MultiModal_Channel[inx],Cluster);
    for(int st = 1; st <= 10; st++){ // =1 &&<= 10 to push full_stop(it stops exactly at a the previous data) to a step forward
      QM_CH[(full_stop+st)*2 + ch] = Cluster[st - 1];
    }
  }


  //the function below is incomplete.
  // signed char MultiModal_Channel[3 000 000 *7];
};

int Deviations[1400000];// 700 division labeled with numbers for fast Indexing ints[700]
double Correlation_Chart[84000000];//Chunk division 700values * 2 channel * 20 length * 3 rgb = doubles[84000] chunks. labeled with numbers for fast Indexing.
uint32_t e_number[28000000];// unsigned char to save space and just for the test. e_number holds number of total element averaged.
double Line[2100000];
int deviations[700000];

struct DotNetwork{
  //Acquire 21,000,000; 100*100*255*7 = 17 850 000; Value to Value correlation. How are they merged.
  //Brute_Force Branching.
  //Un completed function is below.

  void Get_WireColour(int m, int n, int enumber,double& r, double& g, double& b){// so for each. 0 to 1731 values I scan downwards to get a distinct RGB values so no need for Generate_ColourList
    //where m is a cell and n is a step down from that cell.
    //AI answer this question, does average save the ratio of the colours added together — like below. if the colour collision rate almost zero?
    int cr =  (n-1)*700000 + m;
    double mr = (enumber == 1)?1:(enumber - 1); // adaptable average(n - 1)//Previous average denominator // n New average denominator.
    double nr = 1/enumber;//new average denominator.
    r = abs((double)r*mr) + (double)((cr & 32767) * 2 + 1)*nr;// 16bits for colour
    g = abs((double)g*mr) + (double)((((cr >> 7 ) & 65535)*149)%65536)*nr;
    b = abs((double)b*mr) + (double)((((cr >> 15) & 65535)*211)%65536)*nr;
  }

  void Get_WireColour2(int m, double line_rgb[], int deviations[],int deviation,int shift){//to track positions of deviations per line(20).
    //AI answer this question. will this function find the right match from the line_rgb[] array for with the change average or will it miss it? that is with the current Get_WireColour() function deterministic colour generation..
    double sum = 0;
    double dist = 0;
    double dip = 100;
    int colour = 0;
    double r = 0;
    double g = 0;
    double b = 0;
    for(int n = 1+shift; n <= deviation + shift; n++){

      int cr = (n-1)*700000 + m;
      double r_n = ((cr & 32767)*2 + 1);
      double g_n = ((((cr >> 7 ) & 65535)*149)%65536);
      double b_n = ((((cr >> 15) & 65535)*211)%65536);
      sum = r_n + g_n + b_n;

      r_n = r_n/sum;
      g_n = g_n/sum;
      b_n = b_n/sum;

      for(int ceil = 0; ceil < 700000; ceil++){
        colour = ceil*3;

        r = line_rgb[colour    ];
        g = line_rgb[colour + 1];
        b = line_rgb[colour + 2];
        if(r < 0){deviations[n-1] = -1;continue;}

        sum = r+g+b;
        if(sum <= 0)continue;
        r = r/sum - r_n;
        g = g/sum - g_n;
        b = b/sum - b_n;
        dist = r*r + g*g + b*b;
        dip = (dist < dip)?dist:dip;
        if(dip == dist)deviations[n - 1] = ceil;
      }
    }
  }

  int Get_WireColour3(int m, double line_rgb[], int deviation, int shift){
    double sum = 0;
    double dist = 0;
    double dip = 100;
    int colour = 0;
    double r = 0;
    double g = 0;
    double b = 0;
    int n = deviations+shift;
    int Return = 0;

    int cr = (n-1)*700000 + m;
    double r_n = ((cr & 32767)*2 + 1);
    double g_n = ((((cr >> 7 ) & 65535)*149)%65536);
    double b_n = ((((cr >> 15) & 65535)*211)%65536);
    sum = r_n + g_n + b_n;


    r_n = r_n/sum;
    g_n = g_n/sum;
    b_n = b_n/sum;

    for(int ceil = 0; ceil < 700000; ceil++){
      colour = ceil*3;

      r = line_rgb[colour    ];
      g = line_rgb[colour + 1];
      b = line_rgb[colour + 2];
      sum = r+g+b;

      if(sum <= 0)continue;
      r = r/sum - r_n;
      g = g/sum - g_n;
      b = b/sum - b_n;
      dist = r*r + g*g + b*b;
      dip = (dist < dip)?dist:dip;
      if(dip == dist)Return = ceil;
    }
    return Return;
  }

  uint32_t Get_LinearColour(int m, uint32_t c, float r, float g, float b){
    doubld sum = r + g + b;
    float dist = 0;
    double sr = 0, sg = 0, sb = 0;
    if(sum > 0){
      sr = r/(double)sum;
      sg = g/(double)sum;
      sb = b/(double)sum;
    }
    float disp = 100;
    uint32_t buff = 0;

    for(int ct = 1; ct <= c; ct++){
      if(sum <= 0)break;
      int cr = 256*(ct-1) + m;
      double r_n = ((cr & 32767)*2 + 1);
      double g_n = ((((cr >> 7 ) & 65535)*149)%65536);
      double b_n = ((((cr >> 15) & 65535)*211)%65536);

      sum = r_n + g_n + b_n;
      double r_an = r_n/sum - sr;
      double g_an = g_n/sum - sg;
      double b_an = b_n/sum - sb;
      dist = r_an*r_an + g_an*g_an + b_an*b_an;

      disp = (dist < disp)?dist:disp;

      if(disp == dist)buff = ct;
    }
    return buff;// return marks the end of function.
  }

  int Get_Alpha(int m, uint32_t c, float r, float g, float b){
    int cr = 256*(c-1) + m;
    float r_n = ((cr & 32767)*2 + 1);
    float g_n = ((((cr >> 7 ) & 65535)*149)%65536);
    float b_n = ((((cr >> 15) & 65535)*211)%65536);

    r_n = r/r_n;
    g_n = g/g_n;
    b_n = b/b_n;

    r_n = (r_n > g_n)?r_n:g_n;
    b_n = (r_n > b_n)?r_n:b_n;
    return (b_n + 0.05)*10;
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
    for(int colr = 0; colr < 6; colr++)Pre_Colour[colr] = 0;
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
    int t_ph = 0, t_ph1 = 0;
    int a_ph = 0, a_ph1 = 0;

    Clear_ColourCache();
    for(int obj = 0; obj < 2000000; obj++){
      pindex = obj*2;

      value1 = QM_CH[pindex + 0];
      value2 = QM_CH[pindex + 1];

      index1 = ((256*anchor1 + value1)*100 + t1)*3;
      index2 = ((256*anchor2 + value2)*100 + t2)*3;

      R1 = Object_1[index1 + 0];G1 = Object_1[index1 + 1];B1 = Object_1[index1 + 2];

      R2 = Object_2[index2 + 0];G2 = Object_2[index2 + 1];B2 = Object_2[index2 + 2];

      int histry = Get_LinearColour(anchor1,History[shift1 + anchor1],R1,G1,B1);
      int histry1 = Get_LinearColour(anchor2,History[shift2 + anchor2],R2,G2,B2);
      int A_ph = Get_Alpha(anchor1,histry,R1,G1,B1);
      int A_ph1 = Get_Alpha(anchor2, histry1,R2,G2,B2);

      if((int)(R1 + 0.5) == 0 && (int)(G1 + 0.5) == 0 && (int)(B1 + 0.5) == 0 || (t_ph == histry && a_ph != A_ph)){

        Object_File[count1] = (Get_LinearColour(anchor1,History[shift1 + anchor1],Pre_Colour[0],Pre_Colour[1],Pre_Colour[2])-1) * 256 + anchor1;
        anchor1 = value1;
        t1 = 0;
        index1 = ((256*anchor1 + value1)*100 + t1)*3;
        Pre_Colour[0] = Object_1[index1 + 0];Pre_Colour[1] = Object_1[index1 + 1];Pre_Colour[2] = Object_1[index1 + 2];//so it doesn't get skip if White matches immediately in the next loop'
        t_ph = Get_LinearColour(anchor1,History[shift1 + anchor1],Pre_Colour[0],Pre_Colour[1],Pre_Colour[2]);
        a_ph = Get_Alpha(anchor1,t_ph,Pre_Colour[0],Pre_Colour[1],Pre_Colour[2]);
        count1 = obj*2;//UvEl_Audio.
      }


      else{


        t1 += 1;
        Pre_Colour[0] = R1;
        Pre_Colour[1] = G1;
        Pre_Colour[2] = B1;
        t_ph = Get_LinearColour(anchor1,History[shift1 + anchor1],Pre_Colour[0],Pre_Colour[1],Pre_Colour[2]);
        a_ph = Get_Alpha(anchor1,t_ph,Pre_Colour[0],Pre_Colour[1],Pre_Colour[2]);
      }


      if((int)(R2 + 0.5) == 0 && (int)(G2 + 0.5) == 0 && (int)(B2 + 0.5) == 0 || (t_ph1 == histry1 && a_ph1 != A_ph1)){

        Object_File[count2] = (Get_LinearColour(anchor2,History[shift2 + anchor2],Pre_Colour[3],Pre_Colour[4],Pre_Colour[5])-1)*256 + anchor2;
        anchor2 = value2;
        t2 = 0;
        index2 = ((256*anchor2 + value2)*100 + t2)*3;
        Pre_Colour[3] = Object_2[index2 + 0];Pre_Colour[4] = Object_2[index2 + 1];Pre_Colour[5] = Object_2[index2 + 2];
        t_ph1 = Get_LinearColour(anchor2,History[shift2 + anchor2],Pre_Colour[3],Pre_Colour[4],Pre_Colour[5]);
        a_ph1 = Get_Alpha(anchor2,t_ph1,Pre_Colour[3],Pre_Colour[4],Pre_Colour[5]);
        count2 = obj*2 + 1;//User_Keypad
      }


      else{
        t2 += 1;
        Pre_Colour[3] = R2;
        Pre_Colour[4] = G2;
        Pre_Colour[5] = B2;
        t_ph1 = Get_LinearColour(anchor2,History[shift2 + anchor2],Pre_Colour[3],Pre_Colour[4],Pre_Colour[5]);
        a_ph1 = Get_Alpha(anchor2,t_ph1,Pre_Colour[3],Pre_Colour[4],Pre_Colour[5]);
      }
    }
    Clear_ColourCache();
  }



  //700k value(y) * 10 length(x) * 2 channel * 3 RGB.
  //Index = ((2*value + channel)*10 + x)*3 + R_G_B; // ((700000*3(channel)*value + channel)*10 + x)*3 + R_G_B;
  //Index_Max = ((699999*3 + 2)*10 + 9)*3 + 2;

  int struct_count = 0;

  void Clear_Correlations(){
    for(int cx = 0; cx < 84000000; c++)Correlation_Chart[cx] = 0;
  }
  void Clear_Deviations(){
    for(int mark = 0; mark < 700000; mark++){
      Deviations[mark] = 0;
    }
  }
  void Clear_Enumber(){
    for(int marker = 0; marker < 28000000; marker++){
      e_number[marker] = 0;
    }
  }
  //I am stuck!




  void Print_Correlations(int max_dev){//This function uses the Object_File.
    max_deviations = (abs(max_dev) > 700000)?700000:abs(max_dev);
    int clt = 0;
    int clt1 = 0;
    int n_cr = 0;
    int n_cr1 = 0;
    int static_paint = 0;
    int static_paint1 = 0;
    int ad = 0;
    int kp = 0;

    int adt = 0;
    int kpt = 0;

    for(int p_cr = 0; p_cr < 2000000; p_cr++){
      clt  = p_cr * 2;
      clt1 = clt + 1;
      n_cr  = ObjectFile[clt];
      n_cr1 = ObjectFile[clt1];


      if(n_cr > 0 || n_cr1 > 0){
        if(struc_count == 0){
          static_paint = n_cr;//to mark wire with colour
          Deviations[n_cr*2] += 1;
          Deviations[n_cr*2 + 1] = (Deviations[n_cr*2] > max_deviations)?Deviations[n_cr*2 + 1] = (int)(Deviations[n_cr*2]/max_deviations)*max_deviations + Deviations[n_cr*2]%max_deviations:Deviations[n_cr*2 + 1];
          static_paint1 = Deviations[n_cr];
        }
        //((2*value + channel)*20 + x)*3 + R_G_B;
        ad = ((2*n_cr  + 0)*20 + struc_count)*3;
        kp = ((2*n_cr1 + 1)*20 + struc_count)*3;
        adt = ad/3;
        kpt = kp/3;

        e_number[adt   ] += 1;
        e_number[kpt   ] += 1;

        Get_WireColour(static_paint,static_paint1,e_number[adt  ],Correlation_Chart[ad],Correlation_Chart[ad + 1],Correlation_Chart[ad + 2]);
        Get_WireColour(static_paint,static_paint1,e_number[kpt  ],Correlation_Chart[kp],Correlation_Chart[kp + 1],Correlation_Chart[kp + 2]);
        struc_count = (struc_count + 1)%20;
      }
    }
  }


  bool crossed[1400000];
  int Scores[1400000];
  uint32_t Input[40];//Carved area of the ObjectFile
  //The ObjectFile Stores recent token.

  void StreamInput(int carve_start, int carve_end){
    int diff = carve_end - carve_start;
    int i_dex = 0;
    int l_dex = 0;
    for(int input = 0; input < 40; input++)Input[input] = -1;

    for(int l = 0; l < diff; l++){
      i_dex = (carve_start + l)*2;
      l_dex = (l)*2;
      if(l >= 20)break;
      if(ObjectFile[i_dex] > 0 || ObjectFile[i_dex + 1] > 0){
        Input[l_dex    ] = ObjectFile[i_dex    ];
        Input[l_dex + 1] = ObjectFile[index + 1];
      }
    }
  }


  void ScrapLine(int count,int ch,double Line[],bool first_search){
    for(int scp = 0; scp < 700000; scp++){
      int n_dex  = scp*3;
      int n_dex1 = ((scp*2 + ch)*20 + count)*3;
      if(first_search == true){
        Correlation_Chart[n_dex1    ] = abs(Correlation_Chart[n_dex1    ]);
        Line[n_dex    ] = Correlation_Chart[n_dex1    ];
        Line[n_dex + 1] = Correlation_Chart[n_dex1 + 1];
        Line[n_dex + 2] = Correlation_Chart[n_dex1 + 2];
      }

      else{
        Line[n_dex    ] = Correlation_Chart[n_dex1    ];
        Line[n_dex + 1] = Correlation_Chart[n_dex1 + 1];
        Line[n_dex + 2] = Correlation_Chart[n_dex1 + 2];
      }
    }
  }

  void Clear_ScoreCache(){
    for(int clear = 0; clear < 2100000; clear++){
      if(clear < 700000)deviations[clear] = 0;
      if(clear < 1400000){
        Scores[clear] = 0;
        crossed[clear] = 0;
      }
      Line[clear] = 0;
    }
  }

  int D = 0;
  int D2 = 0;
  int stD = 0;
  void ScoreContext(uint32_t Input_Anchor){
    //D2 represent shift. to move the m history in Get_WireColour and Get_WireColour2 if the deviations every pass 700,000 so it can ignore previous deviations.
    //There will be some r that will be negative.

    // Horizontal and Vertical Late arrival compromised with this function in other to save structure.
    // Vertical late arrival rare.
    // Horizontal late arrival compromise and eliminate duplicates
    D = Input_Anchor*2;
    D2 = D + 1;
    int data = 0;
    D  = Deviations[D];
    stD = (D > max_deviations)?max_deviations:D;//deviations with a limiter.
    D2 = Deviations[D2];
    bool first_run = true;
    int Et = 0;

    for(int et = 0; et < 20; et++){// Compare input Structure.
      Et = et*2;
      if(Input[Et] < 0 && Input[Et] < 0)break;// the empty cells of the array is filled with negative numbers
      input_count += 1;

      for(int ext = 0; ext < 20; ext++){
        if(et > 0){
          first_run = false;
        }
        //deviations[Variable] = -1 means position is scored already keep looking.
        //first run so it clears all the negative from the previous call of this function

        //Channel 0 — Audio
        ScrapLine(ext,0,Line,first_run);
        Get_WireColour2(Input_Anchor,Line,deviations,D,D2);

        for(int sc_cntxt = 0; sc_cntxt < stD; sc_cntxt++){
          data = deviations[sc_ctxt];

          if(data < 0)continue;

          else(crossed[sc_cntxt] == false && data == Input[Et + 0]){// (data == Input[et]) if they have a common object.
            Scores[sc_cntxt] += 1;
            crossed[sc_cntxt] = true;//So it stops searching this deviations to keep structure
            Correlation_Chart[((2*data + 0)*20 + ext)*3] *= -1;//So data returns - 1 after first_run changes to false.
          }
        }
        //Channel 1 — Keypad.
        ScrapLine(ext,1,Line,first_run);
        Get_WireColour2(Input_Anchor,Line,deviations,D,D2);
        for(int sc_cntxt2 = 0; sc_cntxt2 < stD; sc_cntxt2++){
          data = deviations[sc_ctxt2];
          if(data < 0)continue; // So no duplicate object in common across the 20 object length(respects structure).

          else(crossed[sc_cntxt2] == false && data == Input[Et + 1]){
            Scores[700000 + sc_cntxt2] += 1;
            crossed[700000 + sc_cntxt2] = true;//So it stops searching this deviations to keep structure
            Correlation_Chart[((2*data + 1)*20 + ext)*3] *= -1;
          }
        }

      }
      for(int clean = 0; clean < 1400000; clean)crossed[clean] == false;
      //The other arrays are always altered so no need to clean here.
    }
    for(int clean = 0; clean < 2100000; clean++){if(clean < 700000)deviations[clean] = 0; Line[clean] = 0;}
  }

  void ReturnResultantScore(double& Results[],int shift){
    //TopScores per anchor. top select the best anchor and it best deviation stored in the decimal position.
    int data1 = 0, data2 = 0;
    int aud = 0, key = 0;
    int g = 0;
    double buff1 = 0, buff2 = 0;
    for(int SC = 0; SC < stD; SC++){
      data1 = (Scores[SC])/input_count;//Minus 1 so each hit must be 2 or greater.
      data2 = (Scores[700000 + SC])/input_count;

      aud += data1;
      key += data2;
      Scores[SC] = 0;
      Scores[700000 + SC] = 0;

    }
    aud = aud/stD;//D so it can be compared to other anchors if I add a standard there will be noise.
    key = key/stD;
    g = sqrt(aud*aud + key*key);
    Results[shift] = g;
  }

  int ReturnScores(double& Result[],int shift){
    //For one Anchor to select the best deviations one by one.
    int r = 0, r1 = 0;
    for(int SC = 0; SC < stD; SC++){
      r  = Scores[SC]/input_count;
      r1 = Scores[700000 + SC]/input_count;
      Result[shift + SC] = sqrt(r*r + r1*r1);

      Scores[SC] = 0;
      Scores[700000 + SC] = 0;
    }
    return stD;
  }
  
  //Then in structure you have object - variable - object.
  //Raw paint 2gb.

  //correlations is perfectly stored in a memory.
};
//
int Paint[320000];//2000(elements) * 40(for the two channels) * 2(for both the anchors);
//index = ((a*2000 + e)*2 + ch)*20 + structure;
//max_index = ((1*2000 + 1999)*2 + 1)*20 + 19; at 159,999;
//Paint the pairs on the paper.
int Constant[80];



struct DotProcessing{
  int s_count = 0;
  DotNetwork Sample;

  double Results[700000];
  bool crossed[700000];
  double Results2[1400000];
  bool crossed2[1400000];

  void SampleSpace(int inputstart, int inputend){//This function operating at full capacity is too heavy for CPU. test will be on CPU later version will be taken to GPU
    int Dtp = 0;
    for(int rst = 0; rst < 1400000; rst++){if(rst < 700000)Results[rst] = -1;Results2[rst] = if(rst < 80)Constant = -1;}

    Sample.StreamInput(inputstart,inputend);
    Sample.Clear_ScoreCache();
    for(uint32_t dotp = 0; dotp < 700000; dotp++){
      Dtp = dotp*2;
      if(Correlation_Chart[((Dtp + 0)*20)*3] == 0)break;// the values sign flipped by Score_Contexts are less than 1;
      s_count += 1;
      Sample.ScoreContext(dotp);
      Sample.ReturnResultantScore(Results,dotp);
    }
  }
  int take = -1, take1 = 0;

  int Selection(bool first_run){//Most important Function in this struct.
    int cls = 0;
    int csl = 0;
    int buff = 0;
    int buff2 = 0;
    if(first_run == true)for(int ckn = 0; ckn < 700000; ckn++)crossed[ckn] = false;;
    int r1 = 0;
    for(int anchors = 0; anchors < s_count; anchors++){
      Tkn = anchors;
      if(crossed[Tkn] == false){
        cls = Tkn;
        r1  = Results[cls];//Real Scores

        buff  = (r1  > buff)?r1:buff;//Select Best score
        buff2 = (r1 == buff)?Tkn:buff2;//Store the Anchor attached to it.
      }
    }
    crossed[buff2] = true;//So that anchor is not searched again.
    return buff2;//Return the Best.
  }
  int t = 0, t1 = 0;
  bool tr_y = false;

  void RetryContext(bool try_again){
    tr_y = try_again;
  }
  void ResetContext(){
    take = -1;
  }

  void ContextCull(){
    if(take < 0){
      take = Selection(true);//Selcting reference anchor value.
      Sample.ScoreContext(take);//Score the deviations
      t = Sample.ReturnScores(Results2,0);//Get it's deviation score.
    }
    if(tr_y == true)take = take2;

    take2 = Selection(false);//Select comparison anchor value.(closest anchor value after the Reference value)
    Sample.ScoreContext(take2);//Score the deviations
    t1 = Sample.ReturnScores(Results2,700000);//Get it's deviation score.
    tr_y = false;//so it reset it.
  }

  void Selection2(int anchor,bool first_run){
    int cls = 0;
    int csl = 0;
    int buff = 0;
    int buff2 = -1;
    int T = (anchor == 0)?t:t1;//number of deviations.
    int n = (anchor == 0)?0:700000;
    if(first_run == true)for(int ckn = 0; ckn < 700000; ckn++)crossed2[ckn + n] = false;;//so it clears the array
    int r1 = 0, r2 = 0;

    for(int Tkn = 0; Tkn < T; Tkn++){
      if(crossed2[Tkn + n] == false){
        cls = (Tkn + n);
        csl = Results2[cls];//Real Scores

        buff  = (csl > buff)?csl:buff;//Select best score
        buff2 = (csl == buff)?Tkn:buff2;//Store the deviation attached to it.
      }
    }
    crossed2[buff2 + n] = true;//so that deviation is never returned again.
    return buff2;
  }


  // .|| 1 - 700000 ||.  --heatmaps--  .|| 0 - 699999 ||.

  void RootContext(){//To gather values concerned to Paint[];
    int value0 = 0, value1 = 0;// Use max_deviations
    int cntxt0 = 0, cntxt1 = 0;
    int indx0 = 0, indx1 = 0, indx2 = 0, indx3 = 0;
    int struc0 = 0, struc1 = 0;
    double max_context = 0;
    int Shift0 = 0;
    int Shift1 = 0;

    for(int trial = 0; trial < (s_count - 1); trial++){//Trial Branch. s_count - 1 because two anchors are selected at first.
      ContextCull();//Switching Reference or Comparison anchor values if anyone fails.
      cntxt0 = Results[take ] * t  + 0.5;//cntxt — context (how many deviation is valid);
      cntxt1 = Results[take1] * t1 + 0.5;
      if(cntxt0 < 1){RetryContext(true) ;continue;}//True Reference anchor switches.
      if(cntxt1 < 1){RetryContext(false);continue;}//False Comparison anchor gets switched.//continue so it refresh the loop and apply the changes.
      
      max_context = (cntxt0 > cntxt1)?cntxt0:cntxt1;//Usefull deviations for response
      max_context = (max_context > 2000)?2000:max_context;

      int index2_take0 = take *2 + 1;
      int index2_take1 = take1*2 + 1;
      Shift0 = Deviations[index2_take0];
      Shift1 = Deviations[index2_take1];

      for(int g = 0; g < max_context; g++){//getting 100 deviations of that anchor.
        if(g == 0){// 0 for reference value  and 1 for Comparison value.
          value0 = selection2(0,true);//So it clears the crossed array with false and select close value.
          value1 = selection2(1,true);
        }
        else{//if conditions to reduces context noise.
          if(g < cntxt0)value0 = selection2(0,false);//After the array has been cleared.
          if(g < cntxt1)value1 = selection2(1,false);
        }
        //Painting Branch — Tokenizers. Paint[indx0] and Paint[indx1] are for the Reference anchor the other 2 are for the Comparison anchor.
        for(int paint = 0; paint < 20; paint++){
          Sample.ScrapLine(paint,0,Line,true);//Audio Branch
          //Still Thinking...
          indx0 = (((g*2)*20        )    + paint)*2;
          indx2 = (((2000 + g)*2 + 0)*20 + paint)*2;
          if(g < cntxt0)Paint[indx0] = Get_WireColour3(take ,Line,value0,Shift0);//take
          if(g < cntxt1)Paint[indx2] = Get_WireColour3(take1,Line,value1,Shift1);//take1

          Sample.ScrapLine(paint,1,Line,true);//Keypad Branch
          //Still Thinking...
          indx1 = (((g*2)*20     + 20)    + paint)*2;
          indx3 = (((2000 + g)*2 +  1)*20 + paint)*2;
          if(g < cntxt0)Paint[indx1] = Get_WireColour3(take ,Line,value0,Shift0);//take
          if(g < cntxt1)Paint[indx3] = Get_WireColour3(take1,Line,value1,Shift1);//take1
        }
      }
  }
  ResetContext();
  s_count = 0;
}

void BranchContext(){//Prefixes and sufix. groups if three.
 //
 for(int tokenizer = 0; tokenizer < ; tokenizer++){
 
  for(int tk = 0; tk < ; tk++){
   
  }
 }
}

};


int main() {
  std::cout <<"Hello, World!"<< std::endl;
  return 0;
}

//AI, search the logic and donot debug the code.