import hmac, hashlib
def sign(image,key):
    return hmac.digest(key,image,"sha256")
def boot(image,tag,key):
    if not image or not hmac.compare_digest(sign(image,key),tag):
        raise ValueError("boot rejected")
    return image
