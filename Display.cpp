#include "Scene.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>
#include <algorithm>
#include <cstdlib>

void play() {
    sf::RenderWindow w(sf::VideoMode({1360,640}), "Gel Run", sf::Style::Close);
    w.setFramerateLimit(100);
    w.setKeyRepeatEnabled(false);
    sf::Font font("C:/Windows/Fonts/bahnschrift.ttf");
    using C = sf::Color;
    C ink(24,29,32), paper(226,234,232), orange(255,131,32), blue(24,141,255), mint(65,223,255);
    auto box = [&](float x,float y,float a,float b,C c) {
        sf::RectangleShape r({a,b});
        r.setPosition({x,y});
        r.setFillColor(c);
        w.draw(r);
    };
    auto label = [&](float x,float y,std::wstring str,C c,unsigned size=17) {
        sf::Text t(font,str,size);
        t.setPosition({x,y});
        t.setFillColor(c);
        w.draw(t);
    };
    w.setView(sf::View(sf::FloatRect({-240,0},{1360,640})));

    // Generate tileable concrete and steel grain once.
    sf::Image grain(sf::Vector2u{256,256});
    unsigned seed=42;
    for(unsigned y=0;y<256;y++) for(unsigned x=0;x<256;x++) {
        seed=1664525u*seed+1013904223u;
        auto v=static_cast<unsigned char>(225+(seed>>28)+(x%4==0?4:0)+8*std::sin(y*0.033+x*0.01));
        grain.setPixel({x,y},C(v,v,v));
    }
    sf::Texture noise(grain);
    noise.setRepeated(true);
    auto panel=[&](float x,float y,float a,float b,C tint,float angle=0.f){
        sf::RectangleShape r({a,b});
        r.setTexture(&noise);
        r.setTextureRect({{int(x),int(y)},{int(a),int(b)}});
        r.setFillColor(tint);
        r.setPosition({x,y});
        r.setRotation(sf::degrees(angle));
        w.draw(r);
    };
    auto dot=[&](float x,float y,float radius,C c){
        sf::CircleShape d(radius);
        d.setPosition({x-radius,y-radius});
        d.setFillColor(c);
        w.draw(d);
    };
    Scene s;
    sf::Clock clock;
    float time = 0;
    bool started = false, paused = false;
    using K = sf::Keyboard::Key;
    using M = sf::Mouse::Button;
    while (w.isOpen()) {
        while (auto e = w.pollEvent()) {
            if (e->is<sf::Event::Closed>()) return;
            if (auto key = e->getIf<sf::Event::KeyPressed>()) {
                if (key->code == K::Escape) return;
                if (key->code == K::R || key->code == K::C) {
                    auto paint = s.tiles;
                    s = Scene{};
                    if (key->code == K::R) s.tiles = paint;
                    started = paused = false;
                }
                if (key->code == K::Space && !s.won) {
                    if (s.running) paused = !paused;
                    else {
                        auto paint = s.tiles;
                        s = Scene{};
                        s.tiles = paint;
                        s.running = started = true;
                    }
                }
            }
        }
        auto p = sf::Mouse::getPosition(w);
        p.x -= 240;
        int hover = -1;
        if (w.hasFocus() && p.x >= 0 && p.x < 1120) {
            int i = p.x / 40;
            float y = i < 22 ? 480.f : 420.f;
            if (p.y >= y-32 && p.y < y+44 && i != 10 && i != 11 && (i < 23 || i > 25)) {
                hover = i;
                if (sf::Mouse::isButtonPressed(M::Left)) s.tiles[i] = Orange;
                if (sf::Mouse::isButtonPressed(M::Right)) s.tiles[i] = Blue;
                if (sf::Mouse::isButtonPressed(M::Middle)) s.tiles[i] = Plain;
            }
        }
        time += std::min(clock.restart().asSeconds(),0.05f);
        while (time >= dt) {
            if (!paused) step(s);
            time -= dt;
        }



        w.clear(ink);
        C white(244,248,247), steel(80,90,96), black(11,15,18);
        for(float x=-240;x<1120;x+=160) for(float y=0;y<480;y+=120){
            bool dark=x==400 || x==1040 || x==-240;
            panel(x,y,159,119,dark?C(58,66,72):C(223,230,232));
            box(x,y,159,2,C(255,255,255,60));
            for(float dx:{7.f,151.f}) dot(x+dx,y+8,1.6f,C(0,0,0,50));
        }
        // Recessed lights and observation window
        for(float x:{-76.f,566.f,1026.f}){
            for(float j=1;j<=24;j++) box(x-j,0,5+2*j,470,C(197,235,255,5));
            box(x,0,5,480,white);
        }
        box(-240,0,1360,16,ink);
        for(float i=0;i<32;i++) box(-240,16+i,1360,1,C(0,0,0,int(85-2.6f*i)));
        box(602,58,370,127,steel);
        box(606,62,362,119,black);
        for(float i=0;i<3;i++){
            float x=612+119*i;
            panel(x,68,114,106,C(46,66,76));
            box(x+12,82,86,3,C(175,213,225));
            panel(x+62,68,18,112,C(225,243,255,22),22);
            box(x,151,114,23,ink);
        }
        box(440,49,80,117,white);
        label(447,46,L"01",ink,62);
        box(448,122,64,2,ink);
        label(449,133,L"GEL TEST",ink,13);
        // Delivery tube and sliding gate
        box(-209,0,82,133,ink);
        box(-199,0,62,122,steel);
        box(-194,0,52,122,black);
        for(float y:{17.f,107.f}){
            panel(-216,y,96,18,white);
            box(-215,y+14,94,4,steel);
        }
        float open=std::min(1.f,s.elapsed/0.28f)*30;
        box(-210-open,128,42,7,mint);
        box(-168+open,128,42,7,mint);
        // Ramp, floor and upper platform
        box(-240,480,1360,160,black);
        for(float x=-240;x<0;x++){
            float y=480+.75f*x;
            box(x,y,1,481-y,ink);
        }
        panel(-240,300,300,19,white,36.87f);
        panel(-240,324,297,6,steel,36.87f);
        box(880,420,240,65,black);
        for(int i=0;i<28;i++){
            float x=i*40.f, y=i<22?480.f:420.f;
            if(i%2==0){
                panel(x,y,79,22,white);
                panel(x,y+24,79,76,steel);
                box(x+4,y+29,71,3,ink);
                for(float dx:{8.f,70.f}) dot(x+dx,y+43,2,ink);
            }
            if(s.tiles[i]!=Plain){
                C gel=s.tiles[i]==Orange?orange:blue;
                box(x,y-2,40,9,gel);
                for(int n=0;n<6;n++){
                    float a=x+4+6*n;
                    dot(a,y+6,4,gel);
                    if((i+n)%3==0) {
                        float h=6.f+(i*17+n*7)%13;
                        box(a-2,y+5,4,h,gel);
                        dot(a,y+5+h,2,gel);
                    }
                }
                box(x+3,y,32,2,C(255,255,255,130));
            }
            if(i==hover) box(x,y-6,40,4,mint);
        }
        // Hinged launch plate with telescopic piston
        float t=s.padTime;
        float lift=t<.09f?t/.09f:std::max(0.f,1-(t-.09f)/.46f);
        float angle=lift*29;
        box(400,480,80,66,black);
        box(419,480-28*lift,7,56+28*lift,white);
        box(415,503,15,33,steel);
        panel(478,491,78,11,white,180+angle);
        panel(477,484,72,4,mint,180+angle);
        dot(478,488,8,ink);
        dot(478,488,4,mint);
        // Pressure switch
        box(933,420,114,12,black);
        box(940,s.won?420.f:415.f,100,10,s.won?mint:C(225,52,38));
        label(959,329,s.won?L"OK":L"B",ink,50);
        // Cargo unit
        box(s.x-16,s.y-16,32,32,ink);
        for(float dx:{-15.f,2.f}) for(float dy:{-15.f,2.f})
            panel(s.x+dx,s.y+dy,13,13,white);
        dot(s.x,s.y,11,steel);
        dot(s.x,s.y,8,black);
        dot(s.x,s.y,5,mint);
        box(-196,0,9,107,C(192,225,249,75));
        box(-151,0,4,107,C(192,225,249,55));
        box(-240,557,1360,83,ink);
        label(-213,570,L"ЛКМ   скольжение",orange);
        label(-18,570,L"ПКМ   отскок",blue);
        label(142,570,L"СКМ   стереть",paper);
        label(315,570,L"Пробел   старт / пауза       R   заново       C   очистить",white);
        label(-213,602,s.won?L"Готово   /   кнопка нажата":paused?L"Пауза":
              !started?L"Доставь груз на кнопку B. Проведи мышью по полу, удерживая кнопку.":
              s.running?L"Испытание идёт":L"Груз остановился. Измени покрытие и нажми пробел.",mint);
        label(889,570,L"Vx    "+std::to_wstring(int(s.vx))+L" px/s",white);
        label(889,602,L"Vy    "+std::to_wstring(int(s.vy))+L" px/s",white);
        w.display();
    }
}



