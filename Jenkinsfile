pipeline {
    agent { label 'windows' }

    parameters {
        choice(name: 'VERSION_INCREMENT', choices: ['patch', 'minor', 'major'], description: 'Please select which type of version you want to increase')
    }
    environment {
        WORKSPACE_PATH = 'C:\\SiliconLabs\\LS-TLJ_Z_Wave2.0_Workspace'
        PROJECT_FOLDER = "C:\\SiliconLabs\\LS-TLJ_Z_Wave2.0_Code_Folder"
        PROJECT_NAME = "LS-TLJ_Z_Wave2.0"
        VERSION_FILE = "zwave_soc_door_lock_keypad\\config\\zw_version_config.h"
    }
    options{
        buildBlocker(useBuildBlocker: true, blockLevel: 'NODE', scanQueueFor: 'ALL', blockingJobs: '^(LS-TLJ_Z_Wave2.0).*$')
    }
    stages {
        stage('Preparing') {
            steps {
                scmSkip(deleteBuild: true, skipPattern:'.*\\[ci skip\\].*')
            }
        }
        stage('Checkout') {
            steps {
                script {
                    echo "The selected branch is: ${env.BRANCH_NAME}"
                    checkout([$class: 'GitSCM', branches: [[name: env.BRANCH_NAME]], userRemoteConfigs: [[credentialsId: 'jenkins_CI_user', url: 'git@github.com:lembergsolutions/LS-TLJ_Z_Wave2.0.git']]])
                }
            }
        }
        stage('Get the Initial Version from File') {
            steps {
                script {
                    def filePath = "${env.WORKSPACE}\\${env.VERSION_FILE}"
                    def versionFile = readFile filePath

                    env.lastCommitMessage = bat(script: "git log -1 --pretty=%%B", returnStdout: true).trim()
                    env.lastCommitHash = bat(script: "git log -1 --pretty=%%H", returnStdout: true).trim()

                    def majorMatch = versionFile =~ /#define APP_VERSION\s+(\d+)/
                    def minorMatch = versionFile =~ /#define APP_REVISION\s+(\d+)/
                    def patchMatch = versionFile =~ /#define APP_PATCH\s+(\d+)/

                    def major = majorMatch ? majorMatch[0][1] as int : 0
                    def minor = minorMatch ? minorMatch[0][1] as int : 0
                    def patch = patchMatch ? patchMatch[0][1] as int : 0

                    initialVersion = "${major}.${minor}.${patch}"

                    echo "Initial version: ${initialVersion}"
                }
            }
        }
        stage('Increment Version') {
            steps {
                script {
                    def versionParts = initialVersion.split('\\.')
                    def major = versionParts[0] as int
                    def minor = versionParts[1] as int
                    def patch = versionParts[2] as int

                    switch (params.VERSION_INCREMENT) {
                        case 'major':
                            major++
                            minor = 0
                            patch = 0
                            break
                        case 'minor':
                            minor++
                            patch = 0
                            break
                        case 'patch':
                            patch++
                            break
                    }

                    def newVersion = "${major}.${minor}.${patch}"
                    echo "New version: ${newVersion}"

                    currentBuild.displayName = newVersion

                    def filePath = env.VERSION_FILE
                    def versionFile = readFile filePath
                    
                    versionFile = versionFile.replaceAll(/#define APP_VERSION\s+\d+/, "#define APP_VERSION ${major}")
                    versionFile = versionFile.replaceAll(/#define APP_REVISION\s+\d+/, "#define APP_REVISION ${minor}")
                    versionFile = versionFile.replaceAll(/#define APP_PATCH\s+\d+/, "#define APP_PATCH ${patch}")

                    writeFile file: filePath, text: versionFile
                }
            }
        }
        stage('Archiving Changelog File') {
            steps {
                script {
                    // Define changelog file path
                    def changelogFile = 'changelog.md'

                    // Generate changelog content
                    def changelogContent = """
Branch: ${env.BRANCH_NAME}
Build version: ${currentBuild.displayName}
Last Commit Message: ${lastCommitMessage}
Last Commit Hash: ${lastCommitHash}
"""

                    // If the changelog file exists, append the new content; otherwise, create the file
                    if (fileExists(changelogFile)) {
                        echo 'Changelog file exists. Appending to the existing file.'
                        writeFile file: changelogFile, text: changelogContent + '\n' + readFile(changelogFile)
                    } else {
                        echo 'Changelog file does not exist. Creating a new file.'
                        writeFile file: changelogFile, text: changelogContent
                    }

                    echo 'Changelog updated:'
                    echo changelogContent
                    archiveArtifacts artifacts: 'changelog.md', onlyIfSuccessful: true
                }
            }
        }
        stage('Copy code to Silicon project folder') {
            steps {
                script {

                    bat "if exist ${env.PROJECT_FOLDER} rmdir /s /q ${env.PROJECT_FOLDER}"

                    bat "if not exist ${env.PROJECT_FOLDER} mkdir ${env.PROJECT_FOLDER}"

                    bat "xcopy ${WORKSPACE} ${env.PROJECT_FOLDER} /E /C /F /H /K /Y /I"
                }
            }
        }
        stage('Build Bootloader') {
            steps {
                script {
                    
                    def buildBootLoader = "C:\\SiliconLabs\\SimplicityStudio\\v5\\developer\\scripting\\runScript.bat -data ${WORKSPACE_PATH} ${PROJECT_FOLDER}\\PythonScripts\\BuildExistingProject_v2.py bootloader-storage-internal-single-zwave -cfg \"GNU ARM v10.3.1 - Default\""
                    
                    powershell script: buildBootLoader

                    echo "Bootloader was successfully built"
                }
            }
        }
        stage('Build Application') {
            steps {
                script {
                    def buildApplication = "C:\\SiliconLabs\\SimplicityStudio\\v5\\developer\\scripting\\runScript.bat -data ${WORKSPACE_PATH} ${PROJECT_FOLDER}\\PythonScripts\\BuildExistingProject_v2.py zwave_soc_door_lock_keypad -cfg \"GNU ARM v10.3.1 - Default\""
                    
                    powershell script: buildApplication

                    echo "Application was successfully built"
                }
            }
        }
        stage('Creating Artifacts') {
            steps {
                script {
                    bat "mkdir images\\Application"
                    bat "mkdir images\\Bootloader"

                    if (fileExists("${env.PROJECT_FOLDER}\\zwave_soc_door_lock_keypad\\artifact\\ZWave_SoC_DoorLockKeypad_Solution-app-only-lz4.gbl")) {
                        bat "copy ${env.PROJECT_FOLDER}\\zwave_soc_door_lock_keypad\\artifact\\ZWave_SoC_DoorLockKeypad_Solution-app-only-lz4.gbl images\\Application\\"
                    } else {
                        echo "ZWave_SoC_DoorLockKeypad_Solution-app-only-lz4.gbl file not found"
                    }

                    if (fileExists("${env.PROJECT_FOLDER}\\zwave_soc_door_lock_keypad\\GNU ARM v10.3.1 - Default\\zwave_soc_door_lock_keypad.bin")) {
                        bat "copy \"${env.PROJECT_FOLDER}\\zwave_soc_door_lock_keypad\\GNU ARM v10.3.1 - Default\\zwave_soc_door_lock_keypad.bin\" images\\Application\\"

                    } else {
                        echo "zwave_soc_door_lock_keypad.bin file not found"
                    }

                    if (fileExists("${env.PROJECT_FOLDER}\\bootloader-storage-internal-single-zwave\\GNU ARM v10.3.1 - Default\\bootloader-storage-internal-single-zwave.bin")) {
                        bat "copy \"${env.PROJECT_FOLDER}\\bootloader-storage-internal-single-zwave\\GNU ARM v10.3.1 - Default\\bootloader-storage-internal-single-zwave.bin\" images\\Bootloader\\"
                    } else {
                        echo "bootloader-storage-internal-single-zwave file not found"
                    }

                    def sourceFolder = "images"
                    def zipPath = "${sourceFolder}\\${PROJECT_NAME}_${currentBuild.displayName}.zip"
                    bat "powershell -Command \"Compress-Archive -Path ${sourceFolder}\\* -DestinationPath ${zipPath}\""

                    archiveArtifacts artifacts: zipPath, onlyIfSuccessful: true, fingerprint: true
                }
            }
        }
        stage('Create and Push Git Tag') {
            when {
                expression { env.BRANCH_NAME == 'develop' || env.BRANCH_NAME == 'main' }
            }
            steps {
                script {
                    def versionParts = currentBuild.displayName.split('\\.')
                    def tagVersion = "v${versionParts.join('.')}"
                    def filePath = "${env.WORKSPACE}\\${env.VERSION_FILE}"
                    def versionFile = readFile filePath
                    echo "Creating and pushing Git tag: ${tagVersion}"

                    sshagent(credentials: ['jenkins_CI_user']) {
                        sh "git config user.email 'jenkinsci@jenkins.com'"
                        sh "git config user.name 'Jenkins CI User'"
                        sh "git add ${filePath}"
                        sh "git commit -m 'Update FW version to ${tagVersion} [ci skip]'"
                        sh "git tag -a ${tagVersion} -m 'Update FW version to ${tagVersion}' -f"
                        sh "git push origin HEAD:${env.BRANCH_NAME} ${tagVersion}"
                    }
                }  
            }
        }
        stage('Clean'){
            steps {
                sh "sudo chown -R jenkins:jenkins ${WORKSPACE}"
                cleanWs()
            }
        }
    }
}
