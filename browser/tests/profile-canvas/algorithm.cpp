#include "ProfileCanvas.h"
#include <array>
#include <cassert>
#include <cstdio>
int main() {
  std::array<uint8_t, 16 * 16 * 4> a, b, c;
  for (size_t i=0;i<a.size();i+=4) {
    a[i]=120;a[i+1]=180;a[i+2]=210;a[i+3]=255;
  }
  b=a;c=a;
  camoufox::ApplyProfileCanvas(a.data(),16,16,123,false);
  camoufox::ApplyProfileCanvas(b.data(),16,16,123,false);
  camoufox::ApplyProfileCanvas(c.data(),16,16,456,false);
  assert(a==b && a!=c);
  camoufox::ApplyProfileCanvas(b.data(),16,16,123,false);
  assert(a==b);
  auto bgra=a;
  for(size_t i=0;i<bgra.size();i+=4) {bgra[i]=210;bgra[i+1]=180;bgra[i+2]=120;}
  camoufox::ApplyProfileCanvas(bgra.data(),16,16,123,true);
  for(size_t i=0;i<a.size();i+=4) {
    assert(a[i]==bgra[i+2] && a[i+1]==bgra[i+1] && a[i+2]==bgra[i]);
    assert(a[i+3]==255);
  }
  std::array<uint8_t,4> crop{120,180,210,255};
  camoufox::ApplyProfileCanvas(crop.data(),1,1,123,false,5,7);
  for(size_t c=0;c<4;++c) assert(crop[c]==a[(7*16+5)*4+c]);
  for (uint8_t alpha : {uint8_t(0),uint8_t(128)}) {
    std::array<uint8_t,4> pixel{20,40,60,alpha};auto before=pixel;
    camoufox::ApplyProfileCanvas(pixel.data(),1,1,123,false);
    assert(pixel==before);
  }
  puts("PASS: seed isolation, repeatability, idempotence, RGBA/BGRA parity, crop consistency, alpha preservation");
}
