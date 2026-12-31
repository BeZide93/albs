Drawable* DynamicMeshModel::createDrawable(H3dMesh* mesh)
{
    DynamicMeshDrawable* drawable = new DynamicMeshDrawable(this, mesh);
    if (drawable == NULL) return NULL;
    drawable->mOwner = sead::DynamicCast<DynamicMeshModel>(drawable->mModel);
    return drawable;
}
