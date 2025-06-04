## Test Cases

We designed the following test cases to validate the grayscale conversion for each method:

- **White pixel** `{255, 255, 255}` → expected output: `255`
- **Black pixel** `{0, 0, 0}` → expected output: `0`
- **Single-channel images** (e.g., `{200, 0, 0}`) to validate correct weight application
- **Mixed values** (e.g., `{45, 100, 180}`) to ensure accurate formula application
- **Non-square images** (e.g., `3×1`) to verify correct iteration logic
- **Pre-filled output buffer** to ensure resizing and cleanup are handled correctly
- **Empty image** (`0×0`) to verify that passing an empty image yields an empty output
- **Invalid grayscale method** to verify that the Invalid method produces zero for all pixels


## CI/CD Pipeline

### Environment

This project relies on several environment settings that are grouped as **Variables** and **Secrets**. These must be configured in your GitHub repository settings to ensure the CI/CD pipeline runs correctly.


#### Variables

- **`WORKING_PATH`**: The folder on the HPC cluster where files will be transferred and processed. Defaults to current directory if not set.
- **`INPUT_FOLDER`**:  The local path to a folder containing input `.ppm` images. If unset, the pipeline will automatically generate random images using a built-in Python utility.
- **`GREYSCALE_METHOD`**: The algorithm to be used for image conversion. Defaults to `Luminosity` if not specified.

#### Secrets

- **`SSH_USERNAME`**: Username used to authenticate to the cluster.
- **`SSH_PRIVATE_KEY`**: The private SSH key used for authentication.
- **`SSH_CERTIFICATE`**: The SSH certificate associated with the private key.
- **`CLUSTER_URL`**: Cineca cluster URL


### Bash Commands

Use the following commands to build, deploy, or run the project locally or via CI/CD. Make sure to replace any placeholders with the appropriate values.

```bash
# Start the SSH agent
eval "$(ssh-agent)"

# Generate the SSH certificate using Smallstep
step ssh certificate <key_name> --provisioner cineca-hpc --no-password --insecure <your_cineca_email>
```

This command generates the following three files:
- `<key_name>` – the private key
- `<key_name>-cert.pub` – the signed SSH certificate
- `<key_name>.pub` – the public key

Copy the contents of:
- `<key_name>` into the `SSH_PRIVATE_KEY` GitHub secret
- `<key_name>-cert.pub` into the `SSH_CERTIFICATE` GitHub secret

SSH certificates are only valid for 12 hours. Make sure to regenerate them if they expire.


### Workflow

The GitHub Actions workflow performs the following steps:

1. Builds and tests the application  
2. Installs and configures Singularity  
3. Builds the Singularity image (`.sif`)  
4. Sets up the SSH connection to the target HPC cluster  
5. Transfers the necessary files  
6. Submits the SLURM job to execute the containerized application

In the final step, the **`job.sh`** script is executed on the cluster. It takes the following environment variables:

- **`input_folder`**: Directory containing input PPM images. If unset, the script will invoke `random_gen_images.py` and use the `random_images/` folder.  
- **`method`**: The grayscale conversion method to be passed to the program.

The script ensures the creation of the `output/` and `logs/` directories and runs the Singularity container with appropriate volume bindings.



### Result

At the end of the workflow, a folder named as your **`WORKING_PATH`** will be present on the cluster. It will contain the following files and directories:

- **`convert_grayscale.sif`**: Singularity image file  
- **`random_gen_images.py`**: Python script to generate random images  
- **`job.sh`**: SLURM job script used to launch the container  
- **`output/`**: Directory containing the converted grayscale images  
- **`logs/`**: Directory containing SLURM standard output and error logs  
- **`random_images/`**: Folder containing randomly generated images (only if no input folder is provided)



## Challenges and Solutions

During the development of this DevOps pipeline, we encountered several notable challenges:

1. **Ensuring Robust Unit Tests**  
   - *Challenge*: The reference implementation relies on a compiled library (`libimage_processing.a`), so without access to the source code, designing edge-case tests to detect miscalculations required careful planning and precision.  
   - *Solution*: We devised targeted test cases (e.g., empty images, invalid enum values, pre-initialized buffers) to exercise boundary conditions. Using Google Test’s fixtures, we generalized setup and teardown logic, ensuring each scenario is isolated and reproducible.

2. **Containerizing with Singularity on a GitHub Runner**  
   - *Challenge*: Building a Singularity image (`.sif`) on GitHub’s hosted runner required installing Singularity in a typically Docker-centric environment.  
   - *Solution*: We added explicit steps in the CI workflow to install Singularity dependencies (e.g., `libseccomp-dev`, `squashfs-tools`). By caching downloaded packages and leveraging Singularity’s build cache, we minimized build time while ensuring the image included all runtime requirements.

3. **Secure Credential Management for HPC Access**  
   - *Challenge*: Transmitting SSH credentials and certificates to the cluster without exposing them publicly.  
   - *Solution*: We stored `SSH_PRIVATE_KEY` and `SSH_CERTIFICATE` in GitHub Secrets. In the CI workflow, these secrets are loaded into `ssh-agent` at runtime. The `step ssh certificate` command generates a time-limited certificate, eliminating long-lived credentials and reducing the attack surface.

4. **Automating SLURM Job Submission**  
   - *Challenge*: Guaranteeing that job scripts (`job.sh`) correctly map host directories into the Singularity container and that SLURM directives align with cluster policies.  
   - *Solution*: We parameterized `job.sh` to read `input_folder` and `method` from environment variables, enabling flexibility. We included directives for standard output/error redirection (`--output=logs/%x_%j.out`, `--error=logs/%x_%j.err`) and explicit resource requests (e.g., `#SBATCH --time=00:10:00`, `#SBATCH --mem=2G`). Extensive local testing with a mock SLURM environment ensured compatibility.

5. **Maintaining Consistency Across Environments**  
   - *Challenge*: Differences between local development machines (e.g., macOS or various Linux distributions) and the HPC environment (Cineca cluster) can lead to subtle discrepancies in library versions or path structures.  
   - *Solution*: By containerizing the application, we encapsulated dependencies and runtime environments. All developers and the CI runner use the same Singularity image, eliminating “it works on my machine” issues.



### Team Members

- **`STEFANO PEDRETTI`**: Tester 
- **`MICHELE MILANI`**: Tester
- **`FEDERICO PINTO`**: DevOps


## License

This project is licensed under the [MIT License](LICENSE).
