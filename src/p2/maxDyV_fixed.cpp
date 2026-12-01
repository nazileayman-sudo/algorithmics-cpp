void maxDyV(int *matriz, int n, int m, int &max1, int &max2) {
    if (n == 1 && m == 1) {
        max1 = matriz[0];
        max2 = INT_MIN;
        return;
    }

    int max1_izq = INT_MIN, max2_izq = INT_MIN;
    int max1_drch = INT_MIN, max2_drch = INT_MIN;

    if (n > 1) {
        int n_1 = n / 2;
        int n_2 = (n % 2) ? n / 2 : n / 2 + 1;
        maxDyV(matriz, n_1, m, max1_izq, max2_izq);
        maxDyV(matriz + n_1 * m, n_2, m, max1_drch, max2_drch);
    } else {
        int m_1 = m / 2;
        int m_2 = (m % 2) ? m / 2 : m / 2 + 1;
        maxDyV(matriz, 1, m_1, max1_izq, max2_izq);
        maxDyV(matriz + m_1, 1, m_2, max1_drch, max2_drch);
    }

    max1 = max(max1_izq, max1_drch);
    max2 = max(min(max1_izq, max1_drch), max(max2_izq, max2_drch));
}
