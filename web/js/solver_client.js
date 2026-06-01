// Solver client for communicating with backend

class SolverClient {
    constructor() {
        this.worker = new Worker('workers/solver_worker.js');
        this.requestId = 0;
        this.pendingRequests = new Map();
        
        this.worker.addEventListener('message', (event) => this.handleWorkerMessage(event));
    }

    async solve(params) {
        return new Promise((resolve, reject) => {
            const requestId = ++this.requestId;
            const timeout = setTimeout(() => {
                this.pendingRequests.delete(requestId);
                reject(new Error('Solver timeout'));
            }, 30000);

            this.pendingRequests.set(requestId, {
                resolve: (result) => {
                    clearTimeout(timeout);
                    resolve(result);
                    this.pendingRequests.delete(requestId);
                },
                reject: (error) => {
                    clearTimeout(timeout);
                    reject(error);
                    this.pendingRequests.delete(requestId);
                }
            });

            this.worker.postMessage({
                type: 'solve',
                id: requestId,
                params: params
            });
        });
    }

    handleWorkerMessage(event) {
        const { type, id, result, error } = event.data;
        
        if (type === 'solve_complete' && this.pendingRequests.has(id)) {
            const request = this.pendingRequests.get(id);
            if (error) {
                request.reject(new Error(error));
            } else {
                request.resolve(result);
            }
        }
    }
}
