pipeline {
    agent { label 'windows' }

    parameters {
        choice(name: 'VERSION_INCREMENT', choices: [ 'patch', 'minor', 'major', 'no_increment' ], description: 'Please select which type of version you want to increase')
    }
    environment {
        WORKSPACE_PATH = 'C:\\SiliconLabs\\LS-TLJ_Z_Wave2.0_Workspace'
        PROJECT_FOLDER_PATH = "C:\\SiliconLabs\\LS-TLJ_Z_Wave2.0_Code_Folder"
        PROJECT_NAME = "LS-TLJ_Z_Wave2.0"
        VERSION_FILE = "zwave_soc_door_lock_keypad\\config\\zw_version_config.h"
        FLASH_SCRIPTS_VERSION = 'Z-WAVE-20250106T150713Z-001'
    }
    options{
        buildDiscarder(logRotator(artifactNumToKeepStr: '3', numToKeepStr: '3'))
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
                    def newVersion = initialVersion
                    def versionParts = initialVersion.split('\\.')
                    def major = versionParts[0] as int
                    def minor = versionParts[1] as int
                    def patch = versionParts[2] as int

                    switch (params.VERSION_INCREMENT) {
                        case 'major':
                            major++
                            minor = 0
                            patch = 0
                            newVersion = "${major}.${minor}.${patch}"
                            echo "New version: ${newVersion}"
                            break
                        case 'minor':
                            minor++
                            patch = 0
                            newVersion = "${major}.${minor}.${patch}"
                            echo "New version: ${newVersion}"
                            break
                        case 'patch':
                            patch++
                            newVersion = "${major}.${minor}.${patch}"
                            echo "New version: ${newVersion}"
                            break
                        case 'no_increment':
                            echo "Version not incremented, staying at ${initialVersion}"
                            break
                    }

                    currentBuild.displayName = newVersion

                    if (params.VERSION_INCREMENT != 'no_increment') {
                        def filePath = env.VERSION_FILE
                        def versionFile = readFile filePath
                        
                        versionFile = versionFile.replaceAll(/#define APP_VERSION\s+\d+/, "#define APP_VERSION ${major}")
                        versionFile = versionFile.replaceAll(/#define APP_REVISION\s+\d+/, "#define APP_REVISION ${minor}")
                        versionFile = versionFile.replaceAll(/#define APP_PATCH\s+\d+/, "#define APP_PATCH ${patch}")

                        writeFile file: filePath, text: versionFile
                    }
                }
            }
        }
        stage('Archiving Changelog File') {
            steps {
                script {
                    def changelogFile = 'changelog.md'

                    def changelogContent = """
Branch: ${env.BRANCH_NAME}
Build version: ${currentBuild.displayName}
Last Commit Message: ${lastCommitMessage}
Last Commit Hash: ${lastCommitHash}
"""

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

                    bat "if exist ${env.PROJECT_FOLDER_PATH} rmdir /s /q ${env.PROJECT_FOLDER_PATH}"

                    bat "if not exist ${env.PROJECT_FOLDER_PATH} mkdir ${env.PROJECT_FOLDER_PATH}"

                    bat "xcopy ${WORKSPACE} ${env.PROJECT_FOLDER_PATH} /E /C /F /H /K /Y /I"
                }
            }
        }
        stage('Copy necessary files to project project folder') {
            steps {
                script {
                    powershell "Expand-Archive -Force -Path 'C:\\Jenkins\\jenkins_windows_agent\\files\\TLJ_FILES\\${env.FLASH_SCRIPTS_VERSION}.zip' -DestinationPath '${env.PROJECT_FOLDER_PATH}'"
                    powershell "Expand-Archive -Force -Path 'C:\\Jenkins\\jenkins_windows_agent\\files\\TLJ_FILES\\${env.FLASH_SCRIPTS_VERSION}.zip' -DestinationPath '${WORKSPACE}'"
                }
            }
        }
        stage('Build Bootloader') {
            steps {
                script {
                    
                    def buildBootLoader = "C:\\SiliconLabs\\SimplicityStudio\\v5\\developer\\scripting\\runScript.bat -data ${WORKSPACE_PATH} ${PROJECT_FOLDER_PATH}\\PythonScripts\\BuildExistingProject_v2.py bootloader-storage-internal-single-zwave -cfg \"GNU ARM v10.3.1 - Default\""
                    
                    powershell script: buildBootLoader

                    echo "Bootloader was successfully built"
                }
            }
        }
        stage('Build Application') {
            steps {
                script {
                    def buildApplication = "C:\\SiliconLabs\\SimplicityStudio\\v5\\developer\\scripting\\runScript.bat -data ${WORKSPACE_PATH} ${PROJECT_FOLDER_PATH}\\PythonScripts\\BuildExistingProject_v2.py zwave_soc_door_lock_keypad -cfg \"GNU ARM v10.3.1 - Default\""
                    
                    powershell script: buildApplication

                    echo "Application was successfully built"
                }
            }
        }
        stage('Creating Artifacts') {
            steps {
                script {
                    def doorLockKeypadFile = "zwave_soc_door_lock_keypad\\artifact\\ZWave_SoC_DoorLockKeypad_Solution-app-only-lz4.gbl"
                    def socDoorLockFile = "zwave_soc_door_lock_keypad\\GNU ARM v10.3.1 - Default\\zwave_soc_door_lock_keypad.bin"
                    def bootloaderStorageFile = "bootloader-storage-internal-single-zwave\\GNU ARM v10.3.1 - Default\\bootloader-storage-internal-single-zwave.bin"


                    if (fileExists("images")) {
                        bat "rmdir /s /q images"
                        bat "mkdir images\\Application"
                        bat "mkdir images\\Bootloader"
                    } else {
                        bat "mkdir images\\Application"
                        bat "mkdir images\\Bootloader"
                    }

                    if (fileExists("${env.PROJECT_FOLDER_PATH}\\${doorLockKeypadFile}")) {
                        bat "copy ${env.PROJECT_FOLDER_PATH}\\${doorLockKeypadFile} images\\Application\\LS-TLJ_zgm130s_OTA_v${currentBuild.displayName}.gbl"
                    } else {
                        echo "ZWave_SoC_DoorLockKeypad_Solution-app-only-lz4.gbl file not found"
                    }

                    if (fileExists("${env.PROJECT_FOLDER_PATH}\\${socDoorLockFile}")) {
                        bat "copy \"${env.PROJECT_FOLDER_PATH}\\${socDoorLockFile}\" images\\Application\\LS-TLJ_zgm130s_SWD_v${currentBuild.displayName}.bin"

                    } else {
                        echo "zwave_soc_door_lock_keypad.bin file not found"
                    }

                    if (fileExists("${env.PROJECT_FOLDER_PATH}\\${bootloaderStorageFile}")) {
                        bat "copy \"${env.PROJECT_FOLDER_PATH}\\${bootloaderStorageFile}\" images\\Bootloader\\LS-TLJ_zgm130s_boot_v${currentBuild.displayName}.bin"
                    } else {
                        echo "bootloader-storage-internal-single-zwave file not found"
                    }

                    def sourceFolder = "images"
                    def zipPath = "${sourceFolder}\\${PROJECT_NAME}_${currentBuild.displayName}.zip"
                    bat "powershell -Command \"Compress-Archive -Force -Path ${sourceFolder}\\* -DestinationPath ${zipPath}\""

                    archiveArtifacts artifacts: zipPath, onlyIfSuccessful: true, fingerprint: true
                }
            }
        }
        stage('Creating Scripts Artifacts') {
            steps {
                script {
                    def socDoorLockFile = "zwave_soc_door_lock_keypad\\GNU ARM v10.3.1 - Default\\zwave_soc_door_lock_keypad.bin"
                    def bootloaderStorageFile = "bootloader-storage-internal-single-zwave\\GNU ARM v10.3.1 - Default\\bootloader-storage-internal-single-zwave.bin"

                    if (fileExists("${env.PROJECT_FOLDER_PATH}\\${socDoorLockFile}")) {
                        bat "copy \"${env.PROJECT_FOLDER_PATH}\\${socDoorLockFile}\" Z-WAVE\\firmware\\LS-TLJ_zgm130s_SWD_v${currentBuild.displayName}.bin"

                    } else {
                        echo "zwave_soc_door_lock_keypad.bin file not found"
                    }

                    if (fileExists("${env.PROJECT_FOLDER_PATH}\\${bootloaderStorageFile}")) {
                        bat "copy \"${env.PROJECT_FOLDER_PATH}\\${bootloaderStorageFile}\" Z-WAVE\\firmware\\LS-TLJ_zgm130s_boot_v${currentBuild.displayName}.bin"
                    } else {
                        echo "bootloader-storage-internal-single-zwave file not found"
                    }
                    def zipPath = "${env.FLASH_SCRIPTS_VERSION}.zip"
                    bat "powershell -Command \"Compress-Archive -Force -Path Z-WAVE -DestinationPath ${env.FLASH_SCRIPTS_VERSION}.zip\""
                    archiveArtifacts artifacts: zipPath, onlyIfSuccessful: true, fingerprint: true
                }
            }
        }
        stage('Increment Version For 2nd Build') {
            steps {
                script {
                    bat "copy ${env.VERSION_FILE} ${env.VERSION_FILE}2"
                    def versionParts = currentBuild.displayName.split('\\.')
                    def major = versionParts[0] as int
                    def minor = versionParts[1] as int
                    def patch = versionParts[2] as int

                    minor++
                    patch = 0

                    def newVersion = "${major}.${minor}.${patch}"
                    echo "New version: ${newVersion}"

                    env.secondBuild = newVersion

                    def secondFilePath = "${env.PROJECT_FOLDER_PATH}\\${env.VERSION_FILE}"
                    def versionFile = readFile secondFilePath
                    
                    versionFile = versionFile.replaceAll(/#define APP_VERSION\s+\d+/, "#define APP_VERSION ${major}")
                    versionFile = versionFile.replaceAll(/#define APP_REVISION\s+\d+/, "#define APP_REVISION ${minor}")
                    versionFile = versionFile.replaceAll(/#define APP_PATCH\s+\d+/, "#define APP_PATCH ${patch}")

                    writeFile file: secondFilePath, text: versionFile
                }
            }
        }
        stage('2nd Build Bootloader') {
            steps {
                script {
                    
                    def buildBootLoader = "C:\\SiliconLabs\\SimplicityStudio\\v5\\developer\\scripting\\runScript.bat -data ${WORKSPACE_PATH} ${PROJECT_FOLDER_PATH}\\PythonScripts\\BuildExistingProject_v2.py bootloader-storage-internal-single-zwave -cfg \"GNU ARM v10.3.1 - Default\""
                    
                    powershell script: buildBootLoader

                    echo "Bootloader was successfully built"
                }
            }
        }
        stage('2nd Build Application') {
            steps {
                script {
                    def buildApplication = "C:\\SiliconLabs\\SimplicityStudio\\v5\\developer\\scripting\\runScript.bat -data ${WORKSPACE_PATH} ${PROJECT_FOLDER_PATH}\\PythonScripts\\BuildExistingProject_v2.py zwave_soc_door_lock_keypad -cfg \"GNU ARM v10.3.1 - Default\""
                    
                    powershell script: buildApplication

                    echo "Application was successfully built"
                }
            }
        }
        stage('2nd Creating Artifacts') {
            steps {
                script {
                    bat "del ${env.VERSION_FILE}"
                    bat "move ${env.VERSION_FILE}2 ${env.VERSION_FILE}"
                    def doorLockKeypadFile = "zwave_soc_door_lock_keypad\\artifact\\ZWave_SoC_DoorLockKeypad_Solution-app-only-lz4.gbl"
                    def socDoorLockFile = "zwave_soc_door_lock_keypad\\GNU ARM v10.3.1 - Default\\zwave_soc_door_lock_keypad.bin"
                    def bootloaderStorageFile = "bootloader-storage-internal-single-zwave\\GNU ARM v10.3.1 - Default\\bootloader-storage-internal-single-zwave.bin"

                    if (fileExists("${env.PROJECT_FOLDER_PATH}\\${doorLockKeypadFile}")) {
                        bat "copy ${env.PROJECT_FOLDER_PATH}\\${doorLockKeypadFile} images\\Application\\LS-TLJ_zgm130s_OTA_v${env.secondBuild}_FOR_TEST.gbl"
                    } else {
                        echo "ZWave_SoC_DoorLockKeypad_Solution-app-only-lz4.gbl file not found"
                    }
                    def sourceFolder = "images"
                    def zipPath = "${sourceFolder}\\${PROJECT_NAME}_${env.secondBuild}_FOR_TEST.zip"
                    bat "powershell -Command \"Compress-Archive -Force -Path ${sourceFolder}\\* -DestinationPath ${zipPath}\""

                    archiveArtifacts artifacts: zipPath, onlyIfSuccessful: true, fingerprint: true
                }
            }
        }

        stage('Create and Push Git Tag') {
            when {
                expression { 
                    ( env.BRANCH_NAME == 'develop' || env.BRANCH_NAME == 'main' || env.BRANCH_NAME ==~ '^release\\/.*' ) && params.VERSION_INCREMENT != 'no_increment' }
            }
            steps {
                script {
                    def versionParts = currentBuild.displayName.split('\\.')
                    def tagVersion = "v${versionParts.join('.')}"
                    def filePath = env.WORKSPACE.replace('\\', '\\\\') + '\\\\' + env.VERSION_FILE.replace('\\', '\\\\')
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
                cleanWs()
            }
        }
    }
}
