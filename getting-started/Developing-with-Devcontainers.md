<h2>Prerequisites</h2>

<ol>
  <li style="margin-bottom: 10px;">
    Docker is installed on your machine. You can download it from <a
      href="https://www.docker.com/">https://www.docker.com/</a>, To run Linux on Windows, Docker requires a
    virtualization engine. For Windows users, select WSL2 instead of Hyper-V. Please use <a
      href="https://www.linkedin.com/pulse/step-guide-how-install-docker-windows-1011-shashank-abhishek/">this guide</a>
    for installing Docker on Windows.
  </li>
  <li style="margin-bottom: 10px;">Download Visual Studio Code from <a
      href="https://code.visualstudio.com/download">https://code.visualstudio.com/download</a>.</li>
  <li style="margin-bottom: 10px;">Download the extension <a
      href="https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.vscode-remote-extensionpack">ms-vscode-remote.vscode-remote-extensionpack</a>,
    which is responsible for generating UI in VS Code to easily start your devcontainer.</li>
</ol>

<div style="padding: 20px;">
  <img src="getting-started/images/devcontainers/1.png" alt="Image 1">
</div>

<h2>Steps</h2>

<ol>
  <li style="margin-bottom: 10px;">After installing the extension, you will find an icon on the VS Code sidebar.
    Clicking it will display all available devcontainers. Note that we haven't created one yet.</li>
  <li style="margin-bottom: 10px;">Within the repository, locate the <a
      href="https://github.com/autosarzs/Dev/blob/main/.devcontainer/devcontainer.json">devcontainer.json</a> file. This
    file is responsible for configuring the devcontainer, including the Docker image, required VS Code extensions,
    necessary packages, and workspace directory setup.</li>
  <li style="margin-bottom: 10px;">Install Git using your preferred method, whether it's command-line based or GUI-based
    tools like Sourcetree or GitKraken. Below are the links:
    <ul>
      <li>For Windows: <a href="https://gitforwindows.org/">Git for Windows</a></li>
      <li>For Linux: <a href="https://git-scm.com/download/linux">Git for Linux</a></li>
    </ul>
  </li>
  <li style="margin-bottom: 10px;">Clone the repo using the following command:
    <ul>
      <li><code>git clone https://github.com/autosarzs/Dev.git</code></li>
    </ul>
  </li>
  <li style="margin-bottom: 10px;">Navigate to the cloned directory and open the <a
      href="https://github.com/autosarzs/Dev/blob/main/autosar.code-workspace">autosar.code-workspace.code</a> file
    using VS Code.</li>
  <li style="margin-bottom: 10px;">VS Code will detect the presence of the <a
      href="https://github.com/autosarzs/Dev/blob/main/.devcontainer/devcontainer.json">devcontainer.json</a> in the
    repo. It will prompt you whether to build the devcontainer. Click "Yes." If the prompt doesn't appear, you can
    trigger it manually by pressing CTRL+SHIFT+P and selecting "Dev Containers: Reopen in a container."</li>

  <div style="padding: 20px;">
    <img src="getting-started/images/devcontainers/3.png" alt="Image 1" style="margin-right: 20px;">
    <img src="getting-started/images/devcontainers/2.png" alt="Image 2">
  </div>

  <li style="margin-bottom: 10px;">Once you press reopen in a container it will take time for the first time to build
    the image and it will fetch the Dockerfile defined in <a
      href="https://github.com/autosarzs/Dev/blob/main/Dockerfile">Dockerfile</a>, which is installig the required
    packaging, compilers and tools</li>

  <li style="margin-bottom: 10px;">
    After the devcontainer builds, it will automatically open in another VSCode window. From there, you can start a new
    terminal and access the devcontainer terminal.
    <div style="padding: 20px;">
      <img src="getting-started/images/devcontainers/4.png" alt="Image 4">
    </div>
  </li>

  <li style="margin-bottom: 10px;">
    To test the environment, simply type <code>make build</code>, The build will be triggered and work without any
    manual
    instructions. Everything you need is specified in the devcontainer itself.
  </li>

  <li style="margin-bottom: 10px;">
    After finishing the development just close the container by also typing CTRL+SHIFT+P and choose close remote connection
    <div style="padding: 20px;">
      <img src="getting-started/images/devcontainers/5.png" alt="Image 5">
    </div>
  </li>

  <li style="margin-bottom: 10px;">
    Next time you want to open the container we won't be building it again we will just execute it and it will be found in the remote connection extension on vscode sidebar as shown
    <div style="padding: 20px;">
      <img src="getting-started/images/devcontainers/6.png" alt="Image 6">
    </div>
  </li>
</ol>