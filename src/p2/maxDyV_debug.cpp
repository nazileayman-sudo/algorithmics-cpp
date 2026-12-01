void maxDyV(int *matriz, int n, int m, int &max1, int &max2) {
    cerr << ">>> Llamada: n=" << n << ", m=" << m << endl;

    if (n == 1 && m == 1) {
        max1 = matriz[0];
        max2 = INT_MIN;
        cerr << ">>> CASO BASE: max1=" << max1 << endl;
        return;
    }

    int max1_izq = 0, max2_izq = 0, max1_drch = 0, max2_drch = 0;

    if (n > 1) {
        int n_1 = n / 2;
        int n_2 = (n % 2) ? n / 2 : n / 2 + 1;
        cerr << ">>> DIVIDIENDO FILAS: izq n=" << n_1 << ", drch n=" << n_2 << endl;
        maxDyV(matriz, n_1, m, max1_izq, max2_izq);
        cerr << ">>> VOLVIO de izq: max1=" << max1_izq << ", max2=" << max2_izq << endl;
        maxDyV(matriz + n_1 * m, n_2, m, max1_drch, max2_drch);
        cerr << ">>> VOLVIO de drch: max1=" << max1_drch << ", max2=" << max2_drch << endl;
    } else {
        int m_1 = m / 2;
        int m_2 = (m % 2) ? m / 2 : m / 2 + 1;
        cerr << ">>> DIVIDIENDO COLUMNAS: izq m=" << m_1 << ", drch m=" << m_2 << endl;
        
        cerr << ">>> LLAMANDO izquierda..." << endl;
        maxDyV(matriz, 1, m_1, max1_izq, max2_izq);
        cerr << ">>> VOLVIO de izq: max1=" << max1_izq << ", max2=" << max2_izq << endl;
        
        cerr << ">>> LLAMANDO derecha..." << endl;
        maxDyV(matriz + m_1, 1, m_2, max1_drch, max2_drch);
        cerr << ">>> VOLVIO de drch: max1=" << max1_drch << ", max2=" << max2_drch << endl;
        
        cerr << ">>> ANTES de combinar (else): max1_izq=" << max1_izq << ", max1_drch=" << max1_drch << endl;
        
        max1 = max(max1_izq, max1_drch);
        max2 = max(min(max1_izq, max1_drch), max(max2_izq, max2_drch));
        
        cerr << ">>> COMBINE (else): max1=" << max1 << ", max2=" << max2 << endl;
        cerr << ">>> RETURN desde else" << endl;
        return;
    }

    max1 = max(max1_izq, max1_drch);
    max2 = max(min(max1_izq, max1_drch), max(max2_izq, max2_drch));
    cerr << ">>> COMBINE (if): max1=" << max1 << ", max2=" << max2 << endl;
}
