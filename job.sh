#!/usr/bin/env bash
# -----------------------------------------------------------------------------
# Copyright © 2025 Federico Pinto
# Licensed under the MIT License – see the LICENSE file for details.
# -----------------------------------------------------------------------------

#SBATCH --job-name=grayscale_task
#SBATCH --output=logs/grayscale_%j.out
#SBATCH --error=logs/grayscale_%j.err
#SBATCH --time=01:00:00
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=2
#SBATCH --mem=4G

# Arguments
#   $1 – directory containing input images  (optional)
#   $2 – grayscale conversion mode         (optional; defaults to “Luminosity”)

INPUT_DIR="${1:-}"
MODE="${2:-Luminosity}"

# If no input directory was supplied, create five random images on the fly.
generate_random_images() {
  echo "No input directory provided - generating demo images…"
  mkdir -p random_images
  for idx in {0..4}; do
    python3 random_gen_images.py "$idx"
  done
  INPUT_DIR="./random_images"
}

# Main
mkdir -p logs
OUTPUT_DIR="./output"
mkdir -p "${OUTPUT_DIR}"

[[ -z "${INPUT_DIR}" ]] && generate_random_images || \
  echo "Using existing input directory: ${INPUT_DIR}"

echo "Launching convert_grayscale.sif"
echo "  • input : ${INPUT_DIR}"
echo "  • output: ${OUTPUT_DIR}"
echo "  • mode  : ${MODE}"

singularity run \
  --bind "$(realpath "${INPUT_DIR}")":/opt/app/input \
  --bind "$(realpath "${OUTPUT_DIR}")":/opt/app/output \
  convert_grayscale.sif /opt/app/input /opt/app/output "${MODE}"