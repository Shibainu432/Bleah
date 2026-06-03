class ParameterManager {
    static validateParameters(params) {
        const required = ['constituent_u_mass', 'alpha_s', 'mu_R'];
        
        for (const key of required) {
            if (!(key in params)) {
                throw new Error('Missing parameter: ' + key);
            }
            if (params[key] <= 0) {
                throw new Error('Invalid parameter: ' + key);
            }
        }
        return true;
    }
}
