from django.contrib import admin
from django.http import HttpResponse
from django.urls import include, path

urlpatterns = [
    path("resources/", include("resources.urls")),
    path('admin/', admin.site.urls),
    path("", lambda request: HttpResponse("Hello world")),
]
