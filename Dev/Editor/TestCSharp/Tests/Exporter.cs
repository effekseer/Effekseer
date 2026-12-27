using System;
using Effekseer.Data;

namespace TestCSharp
{
	class ExporterTest
	{
		public static void Test()
		{
			// A hidden parent is exported if a child inherits its color, even though its model is not
			Effekseer.Core.New();

			var model = new ProceduralModelParameter();
			Effekseer.Core.ProceduralModel.ProceduralModels.Add(model);

			var parent = Effekseer.Core.Root.Children[0];
			parent.IsRendered.SetValue(false);
			parent.DrawingValues.Type.SetValue(RendererValues.ParamaterType.Model);

			var child = parent.AddChild();
			child.RendererCommonValues.ColorInheritType.SetValue(ParentEffectType.Already);

			parent.DrawingValues.Model.ModelReference.SetValue(ModelReferenceType.ProceduralModel);
			parent.DrawingValues.Model.Reference.SetValue(model);
			new Effekseer.Binary.Exporter().Export(Effekseer.Core.Root);

			parent.DrawingValues.Model.ModelReference.SetValue(ModelReferenceType.File);
			parent.DrawingValues.Model.Model.SetAbsolutePath(System.IO.Path.GetFullPath("model.efkmodel"));
			if (parent.DrawingValues.Model.Model.RelativePath == string.Empty) throw new Exception();
			new Effekseer.Binary.Exporter().Export(Effekseer.Core.Root);
		}
	}
}
