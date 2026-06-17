#ifndef MOUSE_H
#define MOUSE_H

class Mouse
{
    private:
        static Mouse* pInstance;

        int iX;
        int iY;

        bool bLButtonPressed;
        bool bRButtonPressed;
        bool bMButtonPressed;
    protected:
    public:
        Mouse();

        static Mouse* CreateInstance();

        int GetX();
        void SetX(int x);
        int GetY();
        void SetY(int y);
        bool GetLButtonPressed();
        void SetLButtonPressed(bool pressed);
        bool GetMButtonPressed();
        void SetMButtonPressed(bool pressed);
        bool GetRButtonPressed();
        void SetRButtonPressed(bool pressed);
};

#endif // MOUSE_H
