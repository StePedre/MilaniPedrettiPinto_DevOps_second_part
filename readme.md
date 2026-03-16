# Software Engineering for HPC: DevOps & CI/CD Pipeline

**Team:** Michele Milani (Tester), Stefano Pedretti (Tester), Federico Pinto (DevOps)

## 📌 Overview
This project represents the second part of the Software Engineering for HPC course. The main objective is to establish a robust DevOps workflow and CI/CD pipeline to automate the testing, containerization, and deployment of a Grayscale Image Conversion utility. The pipeline is designed to securely deploy and execute the containerized application on a High-Performance Computing (HPC) cluster (Cineca) using SLURM job scheduling.

## 🛠️ Technologies
* **Environment & CI/CD:** GitHub Actions, Bash
* **Containerization & HPC:** Singularity, SLURM, Cineca Cluster
* **Security:** SSH, Smallstep (temporary certificates)
* **Testing:** Google Test (C++)

---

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
