from django.http import HttpResponseRedirect
from django.shortcuts import get_object_or_404, render
from django.urls import reverse
from .models import Feedback, Resource, FeedbackForm

# Create your views here.
def home(request):
    resources  = Resource.objects.order_by("name")
    return render(request, "resources/home.html", {"resources":resources})

def resource_page(request, resource_id):
    resource = get_object_or_404(Resource, pk=resource_id)
    return render(request, "resources/resource_detail.html", {"resource":resource})

def contact(request):
    if request.method == "POST":
        form = FeedbackForm(request.POST)
        if form.is_valid():
            form.save()
        return HttpResponseRedirect(reverse("view_feedback"))
    else:
        form = FeedbackForm()
        return render(request, "resources/contact.html", {"form":form})

def view_feedback(request):
    feedback = Feedback.objects.order_by("-pub_date")[:10]
    return render(request, "resources/feedback.html", {"feedback":feedback})
