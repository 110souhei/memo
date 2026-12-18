module.exports = (input, result) => {
    const { f, a, b, eps } = input;
    let exact;

    switch (f) {
        case 'sin':
            // integral of sin(x)+1 from a to b
            exact = (b - a) - (Math.cos(b) - Math.cos(a));
            break;
        case 'exp':
            // integral of exp(x) from a to b
            exact = Math.exp(b) - Math.exp(a);
            break;
        case 'sqrt':
            // integral of sqrt(x) from a to b
            exact = (2 / 3) * (Math.pow(b, 1.5) - Math.pow(a, 1.5));
            break;
        case 'peak':
            // integral of 1/(1+25x^2) from a to b
            exact = (Math.atan(5 * b) - Math.atan(5 * a)) / 5;
            break;
        default:
            // Unknown function type; return the result as-is
            return result;
    }

    if (Math.abs(result - exact) > 20 * eps) {
        return `exact: ${exact}`;
    }
    return result;
};
