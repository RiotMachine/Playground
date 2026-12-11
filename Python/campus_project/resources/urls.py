from django.urls import path

from . import views

urlpatterns = [
    path("", views.home, name="home"),
    path("<int:resource_id>", views.resource_page, name="resource_page"),
    path("contact", views.contact, name="contact"),
    path("feedback", views.view_feedback, name="view_feedback"),
]
