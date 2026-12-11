from django.core.validators import EmailValidator
from django.db import models
from django.forms import ModelForm

DOMAIN = "ju.org"

class Resource(models.Model):
    name        = models.CharField(max_length=200)
    description = models.CharField(max_length=200)
    location    = models.CharField(max_length=200)
    email       = models.EmailField(
        default    = f"help@{DOMAIN}",
        validators = [EmailValidator(allowlist=[DOMAIN])]
    )

    def __str__(self):
        return self.name

class Feedback(models.Model):
    name  = models.CharField(max_length=200)
    email = models.EmailField(
        default    = f"@{DOMAIN}",
        validators = [EmailValidator(allowlist=[DOMAIN])]
    )
    text  = models.TextField()
    pub_date = models.DateTimeField("date published", auto_now_add=True)

    def __str__(self):
        return self.name

class FeedbackForm(ModelForm):
    class Meta:
        model = Feedback
        fields = ["name", "email", "text"]
