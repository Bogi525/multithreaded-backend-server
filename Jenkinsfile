pipeline {
    agent any

    stages {
        stage('Build') {
            steps {
                sh 'mkdir -p build && cd build && cmake .. && cmake --build .'
            }
        }

        stage('Unit tests') {
            steps {
                sh 'cd build && ctest --output-on-failure'
            }
        }
    }
}
