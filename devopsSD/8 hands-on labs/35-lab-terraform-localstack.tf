# main.tf — runs against LocalStack (free AWS emulator on localhost:4566)
terraform {
  required_providers {
    aws = { source = "hashicorp/aws", version = "~> 5.0" }
  }
}

provider "aws" {
  region                      = "ap-south-1"
  access_key                  = "test"
  secret_key                  = "test"
  skip_credentials_validation = true
  skip_requesting_account_id  = true
  s3_use_path_style           = true
  endpoints {
    s3       = "http://localhost:4566"
    sqs      = "http://localhost:4566"
    dynamodb = "http://localhost:4566"
  }
}

variable "env" {
  type    = string
  default = "dev"
}

resource "aws_s3_bucket" "uploads" {
  bucket = "sdlab-uploads-${var.env}"
}

resource "aws_s3_bucket_versioning" "uploads" {
  bucket = aws_s3_bucket.uploads.id
  versioning_configuration { status = "Enabled" }
}

resource "aws_s3_bucket_public_access_block" "uploads" {
  bucket                  = aws_s3_bucket.uploads.id
  block_public_acls       = true
  block_public_policy     = true
  ignore_public_acls      = true
  restrict_public_buckets = true
}

resource "aws_sqs_queue" "jobs_dlq" {
  name = "jobs-dlq-${var.env}"
}

resource "aws_sqs_queue" "jobs" {
  name = "jobs-${var.env}"
  redrive_policy = jsonencode({
    deadLetterTargetArn = aws_sqs_queue.jobs_dlq.arn
    maxReceiveCount     = 5
  })
}

resource "aws_dynamodb_table" "links" {
  name         = "links-${var.env}"
  billing_mode = "PAY_PER_REQUEST"
  hash_key     = "code"
  attribute {
    name = "code"
    type = "S"
  }
  point_in_time_recovery { enabled = true }
}

output "queue_url" { value = aws_sqs_queue.jobs.url }
