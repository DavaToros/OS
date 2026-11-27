float pi(int k) {
    double sum = 0;
    for (int i = 0; i < k; i++) {
        int sign = i % 2 == 0 ? 1 : -1;
        sum += sign / (2.0 * i + 1);
    }
    return 4 * sum;
}

float area(float a, float b) {
    return a * b;
}
