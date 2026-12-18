/*
 * Observer.c
 *
 *  Created on: Dec 10, 2026
 *      Author: benba
 */

#include "observer.h"
#include <stdint.h>

    static const float A[4][4] = {
        { 0.4170f,  0.0000f, 0.2278f, 0.2278f},
        { 0.0000f,  0.0017f, 0.0000f, 0.0000f},
        {-0.2473f,  0.0000f, 0.4052f, 0.4022f},
        {-0.2473f,  0.0000f, 0.4022f, 0.4052f}
    };

    static const float B[4][6] = {
        {0.0039f, 0.0039f,  0.2915f, 0.2915f, 0.0000f,  0.0000f},
        {0.0000f, 0.0000f, -0.0071f, 0.0071f, 0.0001f,  0.0031f},
        {0.0158f, 0.0108f,  0.1236f, 0.1236f, 0.0000f, -1.9595f},
        {0.0108f, 0.0158f,  0.1236f, 0.1236f, 0.0000f,  1.9595f}
    };

    static const float C[4][4] = {
        {1.0000f, -70.0000f,  0.0000f, 0.0000f},
        {1.0000f,  70.0000f,  0.0000f, 0.0000f},
        {0.0000f,   1.0000f,  0.0000f, 0.0000f},
        {0.0000f,   0.0000f, -0.2500f, 0.2500f}
    };

    static const float D[4][6] = {0};

void observer_init(Observer_HandleTypeDef *observer)
{
    for (int i = 0; i < 4; i++)
    {
        observer->x_hat[i] = 0;
        observer->new_x_hat[i] = 0;
        observer->new_y_hat[i] = 0;
    }

}

float dot_product(const float a[], const float b[], int length)
{
    float result = 0.0f;

    for (int i = 0; i < length; i++)
    {
        result += a[i] * b[i];
    }

    return result;
}

void observer_update(Observer_HandleTypeDef *observer, float VL, float VR, float sL, float sR, float psi, float psi_dot)
{
	float U[6] = {VL, VR, sL, sR, psi, psi_dot}; // input vector

    for (int i = 0; i < 4; i++)
    {
        observer->new_x_hat[i] = dot_product(A[i], observer->x_hat, 4)
                     + dot_product(B[i], U, 6);
    }

    // Save the results after calculating all four elements.
    for (int i = 0; i < 4; i++)
    {
        observer->x_hat[i] = observer->new_x_hat[i];
    }

    for (int i = 0; i < 4; i++)
    {
        observer->new_y_hat[i] = dot_product(C[i], observer->x_hat, 4)
                     + dot_product(D[i], U, 6);
    }

    // Save the results after calculating all four elements.
    for (int i = 0; i < 4; i++)
    {
        observer->y_hat[i] = observer->new_y_hat[i];
    }
}
