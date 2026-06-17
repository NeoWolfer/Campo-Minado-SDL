#include <string.h>
#include <time.h>
#include <sdl.h>
#include <SDL_image.h>
#include <SDL_TTF.h>

void Inicializar();
void Jogo(SDL_Surface* screen);
void Jogada(int iJogada);

int iDificult = 6;
int campo[100], iVCampo[100], iVCont = 0, jogada, bomba = 101, iBC = 0, iBCD;
int PosCampX[100], PosCampY[100];
int cont, num, jogadas = 0;
char cv[100];

void Inicializar()
{
	cont = 0;
    iBC = 0;
	iBCD = 0;
	jogadas = 0;

	srand(time(NULL)); // isso faz com que as bombas possam cair em lugares diferentes toda vez que o jogo for iniciado
	for (int i = 0 ; i <= 99 ; i++)
	{
		campo[i] = rand() % iDificult;
		cv[i] = '*';
		if (campo[i] == 0 ) { jogadas++; iBC++; }
		else { campo[i] = 1; }
		iVCampo[i] = 0;
	}
}

int main(int argc, char **argv)
{
	// SDL initialization

	if ( SDL_Init( SDL_INIT_VIDEO ) < 0 ) { return 0;; }

    putenv("SDL_VIDEO_WINDOW_POS");
    putenv("SDL_VIDEO_CENTERED=1");

    SDL_WM_SetCaption("Campo Minado", "Campo Minado");

	SDL_Surface* screen = SDL_SetVideoMode( 180, 224, 0, SDL_HWSURFACE | SDL_DOUBLEBUF | SDL_HWACCEL );

    if(!screen) { return 0; }

    if(TTF_Init() == -1) { return 0; }

    Jogo(screen);

    TTF_Quit();
	SDL_Quit();

	return 0;
}

void Jogo(SDL_Surface* screen)
{
    TTF_Font* fText;
    fText = TTF_OpenFont("arial.ttf", 12);

    TTF_Font* fText2;
    fText2 = TTF_OpenFont("arial.ttf", 15);

    SDL_Color rgbColorText;

    rgbColorText.r =   0;
    rgbColorText.g =   0;
    rgbColorText.b =   0;

	int pixel = 16;

	int position = 56;
	int position_ini = 56;

	SDL_Rect srcRect;

	srcRect.y = 56;
	srcRect.w = pixel;
	srcRect.h = pixel;

	SDL_Rect dstRect;

	dstRect.w = pixel;
	dstRect.h = pixel;

	SDL_Rect telarect;

	telarect.x = 0;
	telarect.y = 0;

	int iPosY = 0;

	cont = 0;
	num = 0;

    Inicializar();

    //Carregando Imagens
	//Fundo
	SDL_Surface* imagetela = IMG_Load ( "tilejogo.png" );

	// Main Loop
	bool done = false;
    while (!done)
    {
        SDL_Event event;
		// imprime o Fundo
		SDL_BlitSurface(imagetela, 0, screen, &telarect);

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT) { done = true; }

            if (event.type == SDL_MOUSEBUTTONDOWN)
            {
                if (event.button.button == SDL_BUTTON_RIGHT)
                {
                    for (int i = 0 ; i < 100 ; i++)
                    {
                        if (((event.motion.x >= PosCampX[i]) && (event.motion.x <= PosCampX[i]+16)) &&
                            ((event.motion.y >= PosCampY[i]) && (event.motion.y <= PosCampY[i]+16)))
                        {
                            if ((iVCampo[i] != 1) && (jogadas < 100) && (cont != 1))
                            {
                                if (iVCampo[i] == 0 ) { iVCampo[i] = 3; cv[i] = 'B'; iBCD++; }
                                else if (iVCampo[i] == 3 ) { iVCampo[i] = 4; cv[i] = 'I'; iBCD--; }
                                else if (iVCampo[i] == 4 ) { iVCampo[i] = 0; cv[i] = '*'; }
                            }
                        }
                    }
                }
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    if (((event.motion.x >= 15) && (event.motion.x <= 38)) &&
                        ((event.motion.y >= 16) && (event.motion.y <= 40)))
                    {
                            Inicializar();
                    }
                    if ((jogadas < 100) && (cont != 1))
                    {
                        for (int i = 0 ; i < 100 ; i++)
                        {
                            if (((event.motion.x >= PosCampX[i]) && (event.motion.x <= PosCampX[i]+16)) &&
                                ((event.motion.y >= PosCampY[i]) && (event.motion.y <= PosCampY[i]+16)))
                            {
                                Jogada(i);
                            }
                        }
                    }
                }
            }
        }

		if (jogadas >= 100)
		{
            SDL_Surface* src_Fim = TTF_RenderText_Blended(fText2, "Parabéns", rgbColorText);
            SDL_Rect dst_rect_Fim = {62, 20, 0, 0};
            TTF_SetFontStyle(fText2, TTF_STYLE_BOLD);
            SDL_BlitSurface(src_Fim, NULL, screen, &dst_rect_Fim);

            SDL_FreeSurface(src_Fim);
		}

		else
		{
		    if (cont == 1)
		    {
                SDL_Surface* src_Fim = TTF_RenderText_Blended(fText2, "Perdeu Preibói", rgbColorText);
                SDL_Rect dst_rect_Fim = {50, 20, 0, 0};
                TTF_SetFontStyle(fText2, TTF_STYLE_BOLD);
                SDL_BlitSurface(src_Fim, NULL, screen, &dst_rect_Fim);

                SDL_FreeSurface(src_Fim);
		    }
		    else
		    {
                char cLifer[19];

                memset(cLifer, '\0', 19);
                sprintf(cLifer, "Minas no campo: %02d", iBC);

                SDL_Surface* src = TTF_RenderText_Blended(fText, cLifer, rgbColorText);
                SDL_Rect dst_rect = {42, 15, 0, 0};
                SDL_BlitSurface(src, NULL, screen, &dst_rect);

                SDL_FreeSurface(src);

                char cLifer2[21];

                memset(cLifer2, '\0', 21);
                sprintf(cLifer2, "Minas desarmadas: %02d", iBCD);

                SDL_Surface* src2 = TTF_RenderText_Blended(fText, cLifer2, rgbColorText);
                SDL_Rect dst_rect2 = {42, 29, 0, 0};
                SDL_BlitSurface(src2, NULL, screen, &dst_rect2);

                SDL_FreeSurface(src2);
		    }
		}

		//imprimir campo
		position = position_ini;

		for (int j = 0 ; j < 99 ; j+=10)
		{
		    iPosY = 0;
			for (int i = j ; i < j+10 ; i++)
			{
				if (cv[i] == '*') { srcRect.y = 56; srcRect.x = 12; }
				else if ((cv[i] == '#') && (bomba == i)) { srcRect.y = 56; srcRect.x = 76; }
				else if  (cv[i] == '#') { srcRect.y = 56; srcRect.x = 92; }
				else if  (cv[i] == 'I') { srcRect.y = 56; srcRect.x = 44; }
				else if  (cv[i] == 'B') { srcRect.y = 56; srcRect.x = 28; }
				else if  (cv[i] == '1') { srcRect.y = 72; srcRect.x = 12; }
				else if  (cv[i] == '2') { srcRect.y = 72; srcRect.x = 28; }
				else if  (cv[i] == '3') { srcRect.y = 72; srcRect.x = 44; }
				else if  (cv[i] == '4') { srcRect.y = 72; srcRect.x = 60; }
				else if  (cv[i] == '5') { srcRect.y = 72; srcRect.x = 76; }
				else if  (cv[i] == '6') { srcRect.y = 72; srcRect.x = 92; }
				else if  (cv[i] == '7') { srcRect.y = 72; srcRect.x = 108; }
				else if  (cv[i] == '8') { srcRect.y = 72; srcRect.x = 124; }
				else { srcRect.y = 56; srcRect.x = 60; }

				dstRect.x = (iPosY * 16) + 12;
				dstRect.y = position;
				PosCampX[i] = dstRect.x;
				PosCampY[i] = dstRect.y;
				SDL_BlitSurface(imagetela, &srcRect, screen, &dstRect);
				iPosY++;
			}
			position = position + 16;
		}
        SDL_Flip(screen);
    }
}

void Jogada(int iJogada)
{
    int jogada = iJogada;

    if ((cont == 0) && (iVCampo[jogada] != 3) && (iVCampo[jogada] != 4))
    {
        iVCont = 1;
        iVCampo[jogada] = 1;

        if (campo[jogada] == 0)
        {
            bomba = jogada;
            for (int i = 0 ; i <= 99 ; i++)
            {
                if (campo[i] == 0) { cv[i] = '#'; }
            }
            cont = 1;
        }
        else
        {
            while (iVCont > 0)
            {
                for (int i = 0 ; i <= 99 ; i++)
                {
                    if (iVCampo[i] == 1)
                    {
                        jogada = i;
                        if (cv[jogada] == '*') { jogadas++; }
                        if ((campo[jogada-11] == 0) && (jogada-11 >= 0) &&
                            (jogada != 10) && (jogada != 20) && (jogada != 30) && (jogada != 40) &&
                            (jogada != 50) && (jogada != 60) && (jogada != 70) && (jogada != 80) && (jogada != 90))
                        {
                            num = num +1;
                        }
                        if ((campo[jogada-10] == 0) && (jogada-10 >= 0)) { num = num +1; }
                        if ((campo[jogada- 9] == 0) && (jogada-9 >= 0) &&
                            (jogada !=  9) && (jogada != 19) && (jogada != 29) && (jogada != 39) && (jogada != 49) &&
                            (jogada != 59) && (jogada != 69) && (jogada != 79) && (jogada != 89) && (jogada != 99))
                        {
                            num = num +1;
                        }
                        if ((campo[jogada-1] == 0) && (jogada-1 >= 0) &&
                            (jogada != 10) && (jogada != 20) && (jogada != 30) && (jogada != 40) &&
                            (jogada != 50) && (jogada != 60) && (jogada != 70) && (jogada != 80) && (jogada != 90))
                        {
                            num = num +1;
                        }
                        if ((campo[jogada+1] == 0) && (jogada+1 < 100) &&
                            (jogada !=  9) && (jogada != 19) && (jogada != 29) && (jogada != 39) && (jogada != 49) &&
                            (jogada != 59) && (jogada != 69) && (jogada != 79) && (jogada != 89) && (jogada != 99))
                        {
                            num = num +1;
                        }
                        if ((campo[jogada+9] == 0) && (jogada+9 < 100) &&
                            (jogada !=  0) && (jogada != 10) && (jogada != 20) && (jogada != 30) && (jogada != 40) &&
                            (jogada != 50) && (jogada != 60) && (jogada != 70) && (jogada != 80) && (jogada != 90))
                        {
                            num = num +1;
                        }
                        if ((campo[jogada+10] == 0) && (jogada+10 < 100)) { num = num +1; }
                        if ((campo[jogada+11] == 0) && (jogada+11 < 100) &&
                            (jogada !=  9) && (jogada != 19) && (jogada != 29) && (jogada != 39) && (jogada != 49) &&
                            (jogada != 59) && (jogada != 69) && (jogada != 79) && (jogada != 89) && (jogada != 99))
                        {
                            num = num +1;
                        }

                        if (num == 1) cv[jogada] = '1';
                        else if (num == 2) cv[jogada] = '2';
                        else if (num == 3) cv[jogada] = '3';
                        else if (num == 4) cv[jogada] = '4';
                        else if (num == 5) cv[jogada] = '5';
                        else if (num == 6) cv[jogada] = '6';
                        else if (num == 7) cv[jogada] = '7';
                        else if (num == 8) cv[jogada] = '8';
                        else {
                            cv[jogada] = ' ';
                            if (((jogada - 11) >=  0) && (iVCampo[jogada - 11] == 0 ) &&
                                (jogada != 10) && (jogada != 20) && (jogada != 30) && (jogada != 40) &&
                                (jogada != 50) && (jogada != 60) && (jogada != 70) && (jogada != 80) && (jogada != 90))
                            { iVCampo[jogada - 11] = 1; iVCont++; }

                            if (((jogada - 10) >=  0) && (iVCampo[jogada - 10] == 0 )) { iVCampo[jogada - 10] = 1; iVCont++; }

                            if (((jogada -  9) >=  0) && (iVCampo[jogada -  9] == 0 ) &&
                                (jogada !=  9) && (jogada != 19) && (jogada != 29) && (jogada != 39) && (jogada != 49) &&
                                (jogada != 59) && (jogada != 69) && (jogada != 79) && (jogada != 89) && (jogada != 99))
                            { iVCampo[jogada -  9] = 1; iVCont++; }

                            if (((jogada -  1) >=  0) && (iVCampo[jogada -  1] == 0 ) &&
                                (jogada != 10) && (jogada != 20) && (jogada != 30) && (jogada != 40) &&
                                (jogada != 50) && (jogada != 60) && (jogada != 70) && (jogada != 80) && (jogada != 90))
                            { iVCampo[jogada -  1] = 1; iVCont++; }

                            if (((jogada +  1) <= 99) && (iVCampo[jogada +  1] == 0 ) &&
                                (jogada !=  9) && (jogada != 19) && (jogada != 29) && (jogada != 39) && (jogada != 49) &&
                                (jogada != 59) && (jogada != 69) && (jogada != 79) && (jogada != 89) && (jogada != 99))
                            { iVCampo[jogada +  1] = 1; iVCont++; }

                            if (((jogada +  9) <= 99) && (iVCampo[jogada +  9] == 0 ) &&
                                (jogada !=  0) && (jogada != 10) && (jogada != 20) && (jogada != 30) && (jogada != 40) &&
                                (jogada != 50) && (jogada != 60) && (jogada != 70) && (jogada != 80) && (jogada != 90))
                            { iVCampo[jogada +  9] = 1; iVCont++; }

                            if (((jogada + 10) <= 99) && (iVCampo[jogada + 10] == 0 )) { iVCampo[jogada + 10] = 1; iVCont++; }

                            if (((jogada + 11) <= 99) && (iVCampo[jogada + 11] == 0 ) &&
                                (jogada !=  9) && (jogada != 19) && (jogada != 29) && (jogada != 39) && (jogada != 49) &&
                                (jogada != 59) && (jogada != 69) && (jogada != 79) && (jogada != 89) && (jogada != 99))
                            { iVCampo[jogada + 11] = 1; iVCont++; }
                        }
                        iVCont--;
                        iVCampo[jogada] = 2;

                        cont = 0;
                        num = 0;

                        if (iVCont <= 0) { break; }
                    }
                }
            }
            for (int j = 0 ; j <= 99 ; j++) {
                iVCampo[j] = 0;
            }
            iVCont = 0;
        }
    }
}
