float pi(int k) {
    double product = 1;
    for (int i = 0; i < k; i++) {
        double n = 2.0 * (i + 1);
        product *= (n / (n - 1)) * (n / (n + 1));
    }
    return 2 * product;
}

float area(float a, float b) {
    return (double)a * b / 2;
}
