// Parameter management utilities

class ParameterManager {
    static validateParameters(params) {
        const required = ['constituent_u_mass', 'alpha_s', 'mu_R'];
        
        for (const key of required) {
            if (!(key in params)) {
                throw new Error(`Missing parameter: ${key}`);
            }
            if (params[key] <= 0) {
                throw new Error(`Invalid parameter value: ${key} must be positive`);
            }
        }
        return true;
    }

    static massScheme(scheme = 'constituent') {
        const schemes = {
            constituent: { u: 0.363, d: 0.363, s: 0.563 },
            current: { u: 0.0022, d: 0.0047, s: 0.095 },
            average: { u: 0.05, d: 0.05, s: 0.1 }
        };
        return schemes[scheme] || schemes.constituent;
    }

    static runningCoupling(Q, Q0 = 1.0, alpha_s0 = 0.118) {
        const beta0 = 11.0;
        const alpha_s = alpha_s0 / (1.0 + (alpha_s0 / Math.PI) * beta0 * Math.log(Q / Q0));
        return alpha_s;
    }

    static renormalizationScale(scenario = 'default') {
        const scales = {
            default: 2.0,
            lattice: 4.0,
            lepton_mass: 0.511,
            z_mass: 91.2
        };
        return scales[scenario] || scales.default;
    }
}
