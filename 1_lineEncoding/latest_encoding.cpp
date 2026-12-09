#include<iostream.h>
#include<graphics.h>
#include<conio.h>

void main()
{
    int gd = DETECT, gm;
    char data[20];
    int ch;

    cout << "Enter binary data: ";
    cin >> data;

    while(1)
    {
        cout << "\n1. Unipolar NRZ";
        cout << "\n2. Polar NRZ";
        cout << "\n3. NRZ Inverted";
        cout << "\n4. Bipolar AMI";
        cout << "\n5. Manchester";
        cout << "\n6. Differential Manchester";
        cout << "\n7. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        if(ch == 7)
            break;

        gd = DETECT;
        initgraph(&gd, &gm, "C:\\TURBOC3\\BGI");

        int high = 150, zero = 200, low = 250;
        int x = 50, w = 40;
        int prev = zero;
        int level = high;
        int alt = high;
        int y1, y2;

        if(ch == 3 || ch == 6)
            prev = high;

        for(int i = 0; data[i] != '\0'; i++)
        {
            char b = data[i];

            switch(ch)
            {
                // Unipolar NRZ
                case 1:
                    y1 = y2 = (b == '1') ? high : zero;
                    break;

                // Polar NRZ
                case 2:
                    y1 = y2 = (b == '1') ? high : low;
                    break;

                // NRZ Inverted
                case 3:
                    if(b == '1')
                        level = (level == high) ? low : high;

                    y1 = y2 = level;
                    break;

                // Bipolar AMI
                case 4:
                    if(b == '0')
                        y1 = y2 = zero;
                    else
                    {
                        y1 = y2 = alt;
                        alt = (alt == high) ? low : high;
                    }
                    break;

                // Manchester
                case 5:
                    y1 = (b == '1') ? high : low;
                    y2 = (y1 == high) ? low : high;
                    break;

                // Differential Manchester
                case 6:
                    if(b == '0')
                        level = (level == high) ? low : high;

                    y1 = level;
                    y2 = (y1 == high) ? low : high;
                    level = y2;
                    break;
            }

            // Common graphics logic

            line(x, prev, x, y1);

            line(x, y1, x+w/2, y1);

            line(x+w/2, y1, x+w/2, y2);

            line(x+w/2, y2, x+w, y2);

            prev = y2;
            x = x+w;
        }

        getch();
        closegraph();
    }
}